module;


#include <iostream>
#include <asio.hpp>
#include <string>
#include <thread>
#include <functional>
#include <stdexcept>
#include <nlohmann/json.hpp>
#include <mutex>
#include <vector>
#include <sodium.h>

export module NetworkManager;

import Session;


using json = nlohmann::json;
using asio::ip::tcp;

export class NetworkManager {
private:
	std::mutex callbackMutex;
	std::vector<std::function<void()>> mainThreadCallbacks;
	asio::io_context io;
	tcp::socket socket{ io };
	Session session;
	asio::executor_work_guard<asio::io_context::executor_type> workGuard{ asio::make_work_guard(io) };
	std::thread ioThread;

	NetworkManager() {
		ioThread = std::thread([this]() {
			io.run();
			});
	}

public:

	NetworkManager(const NetworkManager&) = delete;
	NetworkManager& operator=(const NetworkManager&) = delete;


	~NetworkManager() {
		workGuard.reset();
		io.stop();
		if (ioThread.joinable()) {
			ioThread.join();
		}
	}

	static NetworkManager& get() {
		static NetworkManager instance;
		return instance;
	}

	void enqueueCallback(std::function<void()> callback) {
		if (!callback)
			return;

		std::lock_guard lock(callbackMutex);
		mainThreadCallbacks.push_back(std::move(callback));
	}

	void pollCallbacks() {
		std::vector<std::function<void()>> callbacks;
		{
			std::lock_guard lock(callbackMutex);
			callbacks.swap(mainThreadCallbacks);
		}

		for (auto& callback : callbacks) {
			callback();
		}
	}

	bool connect() {
		try {
			tcp::resolver resolver(io);
			auto endpoint = resolver.resolve("127.0.0.1", "8080");
			asio::connect(socket, endpoint);

			auto client_pk = session.getPublicKey();
			asio::write(socket, asio::buffer(client_pk));

			std::array<uint8_t, crypto_kx_PUBLICKEYBYTES> server_pk{};
			asio::read(socket, asio::buffer(server_pk));

			session.startSession(server_pk);
			return true;
		}
		catch (std::exception& error) {
			std::cout << "Failed to connect\n\n";
			return false;
		}
	}
	void disconnect() {
		socket.close();
	}

	void stop() {
		io.stop();
		ioThread.join();
	}

	void send(std::string text) {
		std::vector<uint8_t> encrypted = session.encrypt(text);
		uint32_t messageSize = encrypted.size();

		std::vector<asio::const_buffer> message = {
			asio::buffer(&messageSize, sizeof(messageSize)),
			asio::buffer(encrypted)
		};
		asio::write(socket, message);
	}

	void signup(std::string login, std::string password, std::function<void(const json&)> onResponse) {
		json data = {
			{ "type", "signup" },
			{ "login", login },
			{ "password", password }
		};

		std::string string = data.dump();
		auto message = session.encrypt(string);

		asio::co_spawn(io, [this, message = std::move(message), onResponse = std::move(onResponse)]() -> asio::awaitable<void> {
			try {
				uint32_t messageSize = static_cast<uint32_t>(message.size());
				std::vector<asio::const_buffer> req = {
					asio::buffer(&messageSize, sizeof(messageSize)),
					asio::buffer(message)
				};
				co_await asio::async_write(socket, req);

				uint32_t responseSize = 0;
				co_await asio::async_read(socket, asio::buffer(&responseSize, sizeof(responseSize)));

				std::vector<uint8_t> responseBuffer(responseSize);
				co_await asio::async_read(socket, asio::buffer(responseBuffer));

				std::string decrypted = session.decrypt(responseBuffer);
				json response = json::parse(decrypted);

				enqueueCallback([onResponse = std::move(onResponse), response = std::move(response)]() {
					onResponse(response);
					});
			}
			catch (std::exception& corutineError) {
				std::cerr << "Corutine error " << corutineError.what() << "\n\n";
				json errJSON = {
					{ "success", false },
					{ "field", "login" },
					{ "error", "Этот логин занят" }
				};
				enqueueCallback([onResponse = std::move(onResponse), errJSON = std::move(errJSON)] {
					onResponse(errJSON);
					});
			}
			}, asio::detached);

	}

	void signin(std::string login, std::string password, std::function<void(const json&)> onResponse) {
		json data = {
			{ "type", "signin" },
			{ "login", login },
			{ "password", password }
		};

		std::string string = data.dump();
		std::vector<uint8_t> encrypted = session.encrypt(string);


		asio::co_spawn(io, [this, encrypted = std::move(encrypted), onResponse = std::move(onResponse)]() -> asio::awaitable<void> {
			try {
				uint32_t reqSize = encrypted.size();

				std::vector<asio::const_buffer> request = {
					asio::buffer(&reqSize, sizeof(reqSize)),
					asio::buffer(encrypted)
				};

				co_await asio::async_write(socket, request);

				uint32_t resSize = 0;
				asio::async_read(socket, asio::buffer(&resSize, sizeof(resSize)));

				std::vector<uint8_t> responseBuffer;

				asio::async_read(socket, asio::buffer(responseBuffer));

				std::string decrypted = session.decrypt(responseBuffer);
				json response = json::parse(decrypted);

				if (onResponse) {
					enqueueCallback([onResponse = std::move(onResponse), response = std::move(response)]() {
						onResponse(response);
						});
				}
			}
			catch (std::exception& error) {
				std::cerr << "Failed to sign in: " << error.what();
				json response = {
					{ "success", false },
					{ "error", "Что-то пошло не так" }
				};
				enqueueCallback([onResponse = std::move(onResponse), response = std::move(response)]() {
					onResponse(response);
					});
			}
			}, asio::detached);
	}
};


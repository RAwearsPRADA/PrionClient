module;


#include <string>

export module AppData;

import AuthStorage;


export enum class AppState {
	Auth,
	Lobby,
	Call
};

export class AppData {
	private:
		std::string token;
		AppData() = default;

	public:
		AppState appState = AppState::Auth;
		char login[32] = "";
		char password[32] = "";

		bool isDragging = false;
		double dragOffsetX = 0.0;
		double dragOffsetY = 0.0;

		AppData(const AppData&) = delete;
		AppData& operator=(const AppData&) = delete;

		static AppData& get() {
			static AppData instanse;
			return instanse;
		}
		
		void InitApp() {
			token = AuthStorage::get().LoadToken();

			if (token.empty()) {
				appState = AppState::Auth;
			}
			else {
				appState = AppState::Lobby;
			}

		}

		AppState GetState() const {
			return appState;
		}

		void SetState(AppState state) {
			appState = state;
		}

		void SetToken(const std::string& tokenValue) {
			token = tokenValue;
			AuthStorage::get().SaveToken(tokenValue);
			appState = AppState::Lobby;
		}

		void Logout() {
			token.clear();
			AuthStorage::get().ClearToken();
			appState = AppState::Auth;
		}
};

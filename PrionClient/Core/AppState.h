#pragma once
#include <string>

enum class AppState {
	Auth,
	Lobby,
	Call
};

struct AppData {
	std::string token;
	bool isAuth = false;
	char nick[32] = "";
	char room[32] = "";
	bool inCall = false;
	bool isMuted = false;

	AppState currentState = AppState::Auth;
	char login[32] = "";
	char password[32] = "";

	bool isDragging = false;
	double dragOffsetX = 0.0;
	double dragOffsetY = 0.0;

	void InitApp();
	void SetToken(const std::string& token);
	void Logout();
};
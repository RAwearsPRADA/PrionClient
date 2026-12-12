#pragma once
#include <string>
#include "AppState.h"
#include "AuthStorage.h"



void AppData::InitApp() {
	token = LoadToken();

	if (token.empty()) {
		isAuth = false;
		currentState = AppState::Auth;
	}
	else {
		isAuth = true;
		currentState = AppState::Lobby;
	}
}

void AppData::SetToken(const std::string& newToken) {
	token = newToken;

	isAuth = true;
	currentState = AppState::Lobby;
}

void AppData::Logout() {
	token.clear();
	ClearToken();
	isAuth = false;
	inCall = false;
	currentState = AppState::Auth;
}
#pragma once
#include <imgui.h>
#include "/Visual Studio Projects/PrionClient/PrionClient/Core/AppState.h"


enum class AuthState {
	SignUp,
	SignIn,
};

struct AuthView {
	AuthState currentState = AuthState::SignIn;
	void SwitchState();
	void LogIn();
	void Register();

};

void RenderAuthView(AuthState& state);

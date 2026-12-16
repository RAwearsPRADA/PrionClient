#include <imgui.h>
#include "AuthView.h"
#include "AuthView/Reg.h"
#include "AuthView/SignInView.h"

void AuthView::SwitchState() {
	if (AuthView::currentState == AuthState::SignIn) {
		AuthView::currentState = AuthState::SignUp;
	}
	else {
		AuthView::currentState = AuthState::SignIn;
	}
}

void RenderAuthView(AuthState& authState) {
	ImDrawList* draw = ImGui::GetWindowDrawList();
	ImVec2 winPos = ImGui::GetWindowPos();
	float winWidth = ImGui::GetWindowWidth();
	ImVec2 windowSize = ImGui::GetWindowSize();

	float windowWidth = 440.0f;
	float windowHeight = 550.0f;
	float xCenter = windowSize.x / 2;
	float yCenter = windowSize.y / 2;
	float headerHeight = 42.0f;

	float windowHeaderHeight = 40.0f;

	//reg window header
	ImVec2 topLeft = ImVec2(xCenter - windowWidth / 2, yCenter - windowHeight / 2);
	ImVec2 rightBottom = ImVec2(xCenter + windowWidth / 2, yCenter + windowHeight / 2);
	draw->AddRectFilled(topLeft, rightBottom, IM_COL32(18, 19, 22, 255), 20.0f);
	draw->AddRect(topLeft, rightBottom, IM_COL32(42, 45, 53, 255), 20.0f);

	//header title
	float windowHeaderLinePos = yCenter - windowHeight / 2 + windowHeaderHeight;
	float lineHeight = ImGui::GetTextLineHeight();
	draw->AddLine(ImVec2(xCenter - windowWidth / 2, windowHeaderLinePos), ImVec2(xCenter + windowWidth / 2, windowHeaderLinePos), IM_COL32(42, 45, 53, 255), 2.0f);

	ImGui::SetCursorPos(ImVec2(xCenter - windowWidth / 2 + 15.0f, yCenter - windowHeight / 2 + 20.0f - lineHeight / 2));
	ImGui::TextColored(ImVec4(0.61f, 0.64f, 0.69f, 1.0f), "TLP PROTOCOL");

	// header badge
	float badgeHeight = 20.0f;
	float badgeWidth = 70.0f;
	float badgePadding = (headerHeight - badgeHeight) / 2;

	ImVec2 badgeTopLeft = ImVec2(xCenter + windowWidth / 2 - 15.0f - badgeWidth, yCenter - windowHeight / 2 + badgePadding);
	ImVec2 badgeBottomRight = ImVec2(xCenter + windowWidth / 2 - 15.0f, yCenter - windowHeight / 2 + (headerHeight - badgePadding));

	//badge bg color rgba(35, 165, 90, 0.3)
	draw->AddRectFilled(badgeTopLeft, badgeBottomRight, IM_COL32(35, 165, 90, 31));
	draw->AddRect(badgeTopLeft, badgeBottomRight, IM_COL32(35, 165, 90, 77), 5);

	const char* badgeText = "v0.1 alpha";
	ImVec2 badgeTextSize = ImGui::CalcTextSize(badgeText);

	ImGui::SetCursorPos(ImVec2(xCenter + windowWidth / 2 - badgeWidth / 2 - badgeTextSize.x / 2 - 15.0f, yCenter - windowHeight / 2 - lineHeight / 2 + badgeHeight));
	ImGui::TextColored(ImVec4(0.1372f, 0.647f, 0.3529f, 0.90f), badgeText);
	float padding = 30.0f;

	//reg state switcher

	float switcherWidth = 375.0f;
	float switcherHeight = 45.0f;
	float switcherPadding = 5.0f;

	float switcherWalk = (windowSize.x - switcherWidth) / 2;
	ImVec2 switcherTopLeft = ImVec2(switcherWalk, yCenter - windowHeight / 2 + headerHeight + padding);
	ImVec2 switcherBottomRight = ImVec2(windowSize.x - switcherWalk, yCenter - windowHeight / 2 + headerHeight + padding + switcherHeight);
	unsigned int switcherBg = IM_COL32(13, 14, 17, 255);

	draw->AddRectFilled(switcherTopLeft, switcherBottomRight, switcherBg, 2.0f);
	draw->AddRect(switcherTopLeft, switcherBottomRight, IM_COL32(53, 57, 69, 255), 2.0f);

	const char* signInBtn = "Вход";
	const char* signUpBtn = "Регистрация";
	ImVec2 signInBtnSize = ImGui::CalcTextSize(signInBtn);
	ImVec2 signUpBtnSize = ImGui::CalcTextSize(signUpBtn);

	ImVec2 signInBtnTopLeft = ImVec2(switcherTopLeft.x + switcherPadding, switcherTopLeft.y + switcherPadding); //left top coords
	ImVec2 signInBtnBottomRight = ImVec2(switcherBottomRight.x - switcherWidth / 2 - switcherPadding, switcherBottomRight.y - switcherPadding);

	ImVec2 signUpBtnTopLeft = ImVec2(signInBtnTopLeft.x + switcherWidth / 2, signInBtnTopLeft.y);
	ImVec2 signUpBtnBottomRight = ImVec2(signInBtnBottomRight.x + switcherWidth / 2, signInBtnBottomRight.y);

	unsigned int activeBtnBg = IM_COL32(27, 29, 34, 255);
	unsigned int unactiveBtnBg = switcherBg;
	unsigned int isSignInBtnActive = authState == AuthState::SignIn ? activeBtnBg : unactiveBtnBg;
	unsigned int isSignUpBtnActive = authState == AuthState::SignUp ? activeBtnBg : unactiveBtnBg;

	ImGui::SetCursorPos(signInBtnTopLeft);
	bool signInBtnClicked = ImGui::InvisibleButton("##signIpBtn", ImVec2(switcherWidth / 2, switcherHeight));
	bool isSignInBtnHovered = ImGui::IsAnyItemHovered();

	ImGui::SetCursorPos(signUpBtnTopLeft);
	bool signUpBtnClicked = ImGui::InvisibleButton("##signUpBtn", ImVec2(switcherWidth / 2, switcherHeight));
	bool isSignUpBtnHovered = ImGui::IsAnyItemHovered();


	draw->AddRectFilled(signInBtnTopLeft, signInBtnBottomRight, isSignInBtnActive, 10.0f);
	draw->AddRectFilled(signUpBtnTopLeft, signUpBtnBottomRight, isSignUpBtnActive, 10.0f);

	if (authState == AuthState::SignIn) { //drawing border for active button
		draw->AddRect(signInBtnTopLeft, signInBtnBottomRight, IM_COL32(53, 57, 69, 255), 10.0f);
		RenderSignInView(ImVec2(switcherWalk, signInBtnBottomRight.y + padding));
	}
	else {
		draw->AddRect(signUpBtnTopLeft, signUpBtnBottomRight, IM_COL32(53, 57, 69, 255), 10.0f);
		RenderRegView(ImVec2(switcherWalk, signInBtnBottomRight.y + padding));
	}

	ImGui::SetCursorPos(ImVec2(switcherTopLeft.x + switcherWidth / 4 - signInBtnSize.x / 2, switcherTopLeft.y + switcherHeight / 2 - lineHeight / 2));
	ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 1.0f), signInBtn);

	ImGui::SetCursorPos(ImVec2(signUpBtnTopLeft.x + switcherWidth / 4 - signUpBtnSize.x / 2, switcherTopLeft.y + switcherHeight / 2 - lineHeight / 2));
	ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 1.0f), signUpBtn);

	if (isSignInBtnHovered || isSignUpBtnHovered) {
		ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
	}

	if (signInBtnClicked && authState != AuthState::SignIn) {
		authState = AuthState::SignIn;

	}

	if (signUpBtnClicked && authState != AuthState::SignUp) {
		authState = AuthState::SignUp;
	}



}

module;


#define _WIN32_WINNT 0x0A00 
#include <asio.hpp>         
#include <imgui.h>
#include <nlohmann/json.hpp>
#include <string>

export module AuthView;

import SignInView;
import NetworkManager;
import Validator;
import AppData;


using json = nlohmann::json;

struct FieldData {
	const char* label;
	const char* hint;
	const char* id;
	char* buffer;
	size_t bufSize;
	bool isPassword;
	std::string name;
};

enum class AuthState {
	SignUp,
	SignIn,
};

export class AuthView {
public:
	AuthState currentState = AuthState::SignIn;
	AuthView() = default;
	AuthView(const AuthView&) = delete;
	AuthView& operator=(const AuthView&) = delete;


	static AuthView& get() {
		static AuthView instance;
		return instance;
	}

	AuthState switchState() {
		currentState = currentState == AuthState::SignIn ? AuthState::SignUp : AuthState::SignIn;
		return currentState;
	}

	void RenderAuthView() {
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
		unsigned int isSignInBtnActive = currentState == AuthState::SignIn ? activeBtnBg : unactiveBtnBg;
		unsigned int isSignUpBtnActive = currentState == AuthState::SignUp ? activeBtnBg : unactiveBtnBg;

		ImGui::SetCursorPos(signInBtnTopLeft);
		bool signInBtnClicked = ImGui::InvisibleButton("##signIpBtn", ImVec2(switcherWidth / 2, switcherHeight));
		bool isSignInBtnHovered = ImGui::IsAnyItemHovered();

		ImGui::SetCursorPos(signUpBtnTopLeft);
		bool signUpBtnClicked = ImGui::InvisibleButton("##signUpBtn", ImVec2(switcherWidth / 2, switcherHeight));
		bool isSignUpBtnHovered = ImGui::IsAnyItemHovered();


		draw->AddRectFilled(signInBtnTopLeft, signInBtnBottomRight, isSignInBtnActive, 10.0f);
		draw->AddRectFilled(signUpBtnTopLeft, signUpBtnBottomRight, isSignUpBtnActive, 10.0f);

		if (currentState == AuthState::SignIn) { //drawing border for active button
			draw->AddRect(signInBtnTopLeft, signInBtnBottomRight, IM_COL32(53, 57, 69, 255), 10.0f);
			SignInView::get().RenderSignInView(ImVec2(switcherWalk, signInBtnBottomRight.y + padding));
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

		if (signInBtnClicked && currentState != AuthState::SignIn) {
			currentState = AuthState::SignIn;

		}

		if (signUpBtnClicked && currentState != AuthState::SignUp) {
			currentState = AuthState::SignUp;
		}
	}

	void RenderRegView(ImVec2 startCoords) {
		ImDrawList* draw = ImGui::GetWindowDrawList();
		ImFont* bigFont = ImGui::GetIO().Fonts->Fonts[1];
		ImFont* thinFont = ImGui::GetIO().Fonts->Fonts[2];
		float yPadding = 15.0f;
		ImVec2 fieldSize = ImVec2(375.0f, 34.0f);

		static bool isLoading = false;
		static std::string errorField = "";
		static std::string errorText = "";
		static std::string errorReason = "";

		const char* title = "Создать аккаунт";
		const char* subtitle = "Зарегистрируйте профиль для доступа к комнатам";

		ImVec2 errorTextSize = ImGui::CalcTextSize(errorText.c_str());
		ImGui::PushFont(bigFont);
		ImVec2 titleSize = ImGui::CalcTextSize(title);
		ImGui::SetCursorPos(startCoords);
		ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 1.0f), title);
		ImGui::PopFont();

		ImVec2 subtitleSize = ImGui::CalcTextSize(subtitle);
		ImGui::SetCursorPos(ImVec2(startCoords.x, startCoords.y + titleSize.y + 4.0f));
		ImGui::TextColored(ImVec4(0.71f, 0.71f, 0.71f, 1.0f), subtitle);

		static char login[32] = ""; //static to keep it alive in every frame
		static char password[32] = "";
		static char repeatPassword[32] = "";

		FieldData fields[] = {
			{ "Логин или ник",    "Введите логин...",     "##login",   login,      sizeof(login),      false, "login" },
			{ "Пароль",           "••••••••",             "##pass",    password,       sizeof(password),       true, "password" },
			{ "Повторите пароль", "••••••••",             "##repass",  repeatPassword, sizeof(repeatPassword), true, "repassword" }
		};

		float padY = (fieldSize.y - ImGui::GetFontSize()) * 0.5f;

		ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 4.0f);
		ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(12.0f, padY));
		ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);

		ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(13, 14, 17, 255));
		ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, IM_COL32(20, 22, 27, 255));
		ImGui::PushStyleColor(ImGuiCol_FrameBgActive, IM_COL32(25, 28, 35, 255));
		ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(35, 38, 46, 255));
		ImGui::PushStyleColor(ImGuiCol_TextDisabled, IM_COL32(90, 95, 105, 255));

		float currentY = startCoords.y + titleSize.y + 4.0f + subtitleSize.y + yPadding;

		for (const auto& f : fields) {
			ImVec2 labelSize = ImGui::CalcTextSize(f.label);

			ImGui::SetCursorPos(ImVec2(startCoords.x, currentY));
			ImGui::TextColored(ImVec4(0.79f, 0.79f, 0.79f, 1.0f), f.label);
			if (f.name == errorField) {
				ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(255, 0, 0, 90));
				ImGui::SetCursorPos(ImVec2(startCoords.x + labelSize.x, currentY));
				ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), (" (" + errorText + ")").c_str());

			}
			currentY += ImGui::GetFontSize() + 6.0f;

			ImGui::SetCursorPos(ImVec2(startCoords.x, currentY));
			ImGui::SetNextItemWidth(fieldSize.x);

			ImGuiInputTextFlags flags = f.isPassword ? ImGuiInputTextFlags_Password : 0;
			ImGui::InputTextWithHint(f.id, f.hint, f.buffer, f.bufSize, flags);

			if (f.name == errorField) {
				ImGui::PopStyleColor();
			}
			currentY += fieldSize.y + yPadding;
		}

		const char* btnText = "Зарегистрироваться";
		ImGui::PushFont(thinFont);
		ImVec2 btnTextSize = ImGui::CalcTextSize(btnText);
		ImVec2 btnTopLeft = ImVec2(startCoords.x, currentY + 2 * padY);
		ImVec2 btnBottomRight = ImVec2(startCoords.x + fieldSize.x, currentY + 2 * padY + fieldSize.y);
		ImGui::SetCursorPos(btnTopLeft);
		bool isRegBtnClicked = ImGui::InvisibleButton("##regBtn", fieldSize);
		bool isHovered = ImGui::IsItemHovered();
		unsigned int regularColor = IM_COL32(35, 165, 90, 255);
		unsigned int hoveredColor = IM_COL32(41, 190, 104, 255);
		draw->AddRectFilled(btnTopLeft, btnBottomRight, isHovered ? hoveredColor : regularColor, 4.0f);
		ImGui::SetCursorPos(ImVec2(btnTopLeft.x + fieldSize.x / 2 - btnTextSize.x / 2,
			btnTopLeft.y + fieldSize.y / 2 - btnTextSize.y / 2));
		ImGui::TextColored(ImVec4(0, 0, 0, 255), btnText);
		ImGui::PopFont();


		ImGui::PopStyleColor(5);
		ImGui::PopStyleVar(3);

		if (isRegBtnClicked && !isLoading) {
			std::string pass(password);
			std::string repeatPass(repeatPassword);

			if (pass != repeatPass) {
				errorField = "repassword";
				errorText = "пароли должны совпадать";
			}
			else {
				ValidatorResponse response = Validator::get().validateSignupData(std::string(login), pass);

				if (response.success) {
					errorField = "";
					errorText = "";
					NetworkManager::get().signup(std::string(login), std::string(password), [](const json& result) {
						isLoading = false;
						if (result.value("success", false)) {
							login[0] = '\0';
							password[0] = '\0';
							repeatPassword[0] = '\0';
							AuthView::get().switchState();
						}
						else {
							errorField = result.value("field", "login");
							errorText = result.value("error", "Этот логин уже занят");
						}
						});
				}
				else {
					errorField = response.field;
					errorText = response.error;
				}
			}
		}
	}
};

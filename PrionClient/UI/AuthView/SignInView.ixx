module;

#include <imgui.h>
#include <GLFW/glfw3.h>
#include <string>


export module SignInView;

import Validator;

struct FieldData {
	const char* label;
	const char* hint;
	const char* id;
	char* buffer;
	size_t bufferSize;
	bool isPassword;
	std::string name;
};

export class SignInView {

public:

	SignInView() = default;
	SignInView(const SignInView&) = delete;
	SignInView& operator=(const SignInView&) = delete;

	static SignInView& get() {
		static SignInView instance;
		return instance;
	}

	void RenderSignInView(ImVec2 startCoords) {
		static char errorText[64] = "Неправильный логин или пароль";
		static ImVec2 errorTextSize = ImGui::CalcTextSize(errorText);
		static bool isLoading = false;
		static bool hasError = false;
		ImDrawList* draw = ImGui::GetWindowDrawList();

		ImFont* standartFont = ImGui::GetIO().Fonts->Fonts[0];
		ImFont* bigFont = ImGui::GetIO().Fonts->Fonts[1];
		ImFont* thinFont = ImGui::GetIO().Fonts->Fonts[2];

		const char* title = "С возвращением";
		const char* subtitle = "Введите данные учётной записи для входа в сеть";

		float yPadding = 15.0f;
		ImVec2 fieldSize = ImVec2(375.0f, 34.0f);

		ImGui::SetCursorPos(startCoords);
		ImGui::PushFont(bigFont);
		ImVec2 titleSize = ImGui::CalcTextSize(title);
		ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 1.0f), title);
		ImGui::PopFont();

		ImVec2 subtitleSize = ImGui::CalcTextSize(subtitle);
		ImGui::SetCursorPos(ImVec2(startCoords.x, startCoords.y + titleSize.y + 4.0f));
		ImGui::TextColored(ImVec4(0.71f, 0.71f, 0.71f, 1.0f), subtitle);

		float currentY = startCoords.y + titleSize.y + subtitleSize.y + yPadding * 2;
		float padY = (fieldSize.y - ImGui::GetFontSize()) * 0.5;

		ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 4.0f);
		ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(12.0f, padY));
		ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);

		ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(13, 14, 17, 255));
		ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, IM_COL32(20, 22, 27, 255));
		ImGui::PushStyleColor(ImGuiCol_FrameBgActive, IM_COL32(25, 28, 35, 255));
		ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(35, 38, 46, 255));
		ImGui::PushStyleColor(ImGuiCol_TextDisabled, IM_COL32(90, 95, 105, 255));

		static char login[32] = "";
		static char password[32] = "";

		FieldData fields[] = {
			{ "Логин или никнейм", "Введите логин", "##login", login, sizeof(login), false, "login" },
			{ "Пароль", "••••••••", "##password", password, sizeof(password), true, "password" }
		};

		if (hasError) {
			ImGui::SetCursorPos(ImVec2(startCoords.x, currentY));
			ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), errorText);
			currentY += errorTextSize.y + 4.0f;
			ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(255, 0, 0, 90));

		}

		for (auto& field : fields) {

			ImGui::SetCursorPos(ImVec2(startCoords.x, currentY));
			ImGui::TextColored(ImVec4(0.71f, 0.71f, 0.71f, 1.0f), field.label);
			currentY += ImGui::GetFontSize() + 4.0f;

			ImGui::SetCursorPos(ImVec2(startCoords.x, currentY));
			ImGui::SetNextItemWidth(fieldSize.x);

			ImGuiInputTextFlags flags = field.isPassword == true ? ImGuiInputTextFlags_Password : 0;
			ImGui::InputTextWithHint(field.id, field.hint, field.buffer, field.bufferSize, flags);

			currentY += fieldSize.y + yPadding;
		}

		if (hasError) {
			ImGui::PopStyleColor();
		}
		const char* btn = "Войти";
		ImVec2 btnTextSize = ImGui::CalcTextSize(btn);
		ImVec2 btnTopLeft = ImVec2(startCoords.x, currentY + yPadding * 1.5);
		ImVec2 btnBottomRight = ImVec2(startCoords.x + fieldSize.x, currentY + yPadding * 1.5 + fieldSize.y);

		ImGui::SetCursorPos(btnTopLeft);
		bool isBtnClicked = ImGui::InvisibleButton("##signInBtn", fieldSize);
		bool isHovered = ImGui::IsItemHovered();
		unsigned int regularColor = IM_COL32(35, 165, 90, 255);
		unsigned int hoveredColor = IM_COL32(41, 190, 104, 255);

		draw->AddRectFilled(btnTopLeft, btnBottomRight, isHovered ? hoveredColor : regularColor, 4.0f);

		ImVec2 textPos = ImVec2(btnBottomRight.x - fieldSize.x / 2 - btnTextSize.x / 2, btnBottomRight.y - fieldSize.y / 2 - btnTextSize.y / 2);
		ImGui::SetCursorPos(textPos);
		ImGui::TextColored(ImVec4(0, 0, 0, 255), btn);


		ImGui::PopStyleColor(5);
		ImGui::PopStyleVar(3);

		if (isBtnClicked && !isLoading) {
			std::string username(login);
			std::string pass(password);

			ValidatorResponse validation = Validator::get().validateSignupData(login, pass);
			if (validation.error.length()) {
				hasError = true;
			}
			else {
				hasError = false;

			}
		}

	}

};
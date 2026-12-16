#pragma once
#include <imgui.h>


struct FieldData {
	const char* label;
	const char* hint;
	const char* id;
	char* buffer;
	size_t bufferSize;
	bool isPassword;
};

void RenderSignInView(ImVec2 startCoords) {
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
		{ "Логин или никнейм", "Введите логин", "##login", login, sizeof(login), false },
		{ "Пароль", "••••••••", "##password", password, sizeof(password), true}
	};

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

	const char* signInBtn = "Войти";


	ImGui::PopStyleColor(5);
	ImGui::PopStyleVar(3);
}

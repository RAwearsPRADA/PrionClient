#pragma once
#include <imgui.h>


struct FieldData {
	const char* label;
	const char* hint;
	const char* id;
	char* buffer;
	size_t bufSize;
	bool isPassword;
};

void RenderRegView(ImVec2 startCoords) {

	ImDrawList* draw = ImGui::GetWindowDrawList();
	ImFont* bigFont = ImGui::GetIO().Fonts->Fonts[1];

	ImFont* thinFont = ImGui::GetIO().Fonts->Fonts[2];
	float yPadding = 15.0f;
	ImVec2 fieldSize = ImVec2(375.0f, 34.0f);

	const char* title = "Создать аккаунт";
	const char* subtitle = "Зарегистрируйте профиль для доступа к комнатам";

	ImGui::PushFont(bigFont);
	ImVec2 titleSize = ImGui::CalcTextSize(title);
	ImGui::SetCursorPos(startCoords);
	ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 1.0f), title);
	ImGui::PopFont();

	ImVec2 subtitleSize = ImGui::CalcTextSize(subtitle);
	ImGui::SetCursorPos(ImVec2(startCoords.x, startCoords.y + titleSize.y + 4.0f));
	ImGui::TextColored(ImVec4(0.71f, 0.71f, 0.71f, 1.0f), subtitle);
	
	static char login[32] = ""; //static to keep it alive in every frame
	static char pass[32] = "";
	static char repeatPass[32] = "";

	FieldData fields[] = {
		{ "Логин или ник",    "Введите логин...",     "##login",   login,      sizeof(login),      false },
		{ "Пароль",           "••••••••",             "##pass",    pass,       sizeof(pass),       true },
		{ "Повторите пароль", "••••••••",             "##repass",  repeatPass, sizeof(repeatPass), true }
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
		ImGui::SetCursorPos(ImVec2(startCoords.x, currentY));
		ImGui::TextColored(ImVec4(0.79f, 0.79f, 0.79f, 1.0f), f.label);
		currentY += ImGui::GetFontSize() + 6.0f;

		ImGui::SetCursorPos(ImVec2(startCoords.x, currentY));
		ImGui::SetNextItemWidth(fieldSize.x); 

		ImGuiInputTextFlags flags = f.isPassword ? ImGuiInputTextFlags_Password : 0;
		ImGui::InputTextWithHint(f.id, f.hint, f.buffer, f.bufSize, flags);

		currentY += fieldSize.y + yPadding;
	}

	const char* btnText = "Зарегистрироваться";
	ImGui::PushFont(thinFont);
	ImVec2 btnTextSize = ImGui::CalcTextSize(btnText);
	ImVec2 btnTopLeft = ImVec2(startCoords.x, currentY + 2 * padY);
	ImVec2 btnBottomRight = ImVec2(startCoords.x + fieldSize.x, currentY + 2 * padY + fieldSize.y);
	ImGui::SetCursorPos(btnTopLeft);
	bool isRegBtnClicked = ImGui::InvisibleButton("##regBtn", ImVec2(fieldSize.x, fieldSize.y));
	bool isHovered = ImGui::IsItemHovered();
	unsigned int regularColor = IM_COL32(35, 165, 90, 255);
	unsigned int hoveredColor = IM_COL32(41, 190, 104, 255);
	draw->AddRectFilled(btnTopLeft, btnBottomRight, isHovered? hoveredColor: regularColor, 4.0f);
	ImGui::SetCursorPos(ImVec2(btnTopLeft.x + fieldSize.x / 2 - btnTextSize.x / 2, 
		btnTopLeft.y + fieldSize.y / 2 - btnTextSize.y / 2));
	ImGui::TextColored(ImVec4(0, 0, 0, 255), btnText);
	ImGui::PopFont();


	ImGui::PopStyleColor(5);
	ImGui::PopStyleVar(3);

}

#include "Header.h"
#include <imgui.h>

HeaderButtons RenderHeader(float headerHeight) {
	HeaderButtons buttons;

	ImDrawList* draw = ImGui::GetWindowDrawList();
	ImVec2 winPos = ImGui::GetWindowPos();
	float winWidth = ImGui::GetWindowWidth();

    draw->AddRectFilled(winPos, ImVec2(winPos.x + winWidth, winPos.y + headerHeight), IM_COL32(18, 19, 22, 255));
    draw->AddLine(ImVec2(winPos.x, winPos.y + headerHeight), ImVec2(winPos.x + winWidth, winPos.y + headerHeight), IM_COL32(42, 45, 53, 255), 1.0f);

    ImVec2 dotCenter(winPos.x + 20.0f, winPos.y + headerHeight * 0.5f);
    draw->AddCircleFilled(dotCenter, 7.0f, IM_COL32(35, 165, 90, 50));
    draw->AddCircleFilled(dotCenter, 4.0f, IM_COL32(35, 165, 90, 255));

    float textY = (headerHeight - ImGui::GetTextLineHeight()) * 0.5f;
    ImGui::SetCursorPos(ImVec2(36.0f, textY));
    ImGui::TextColored(ImVec4(0.95f, 0.95f, 0.96f, 1.0f), "PRION");

    float sqSize = 28.0f;
    float padding = 8.0f;
    float sqY = winPos.y + (headerHeight - sqSize) * 0.5f;
    float r = 6.0f;

    // Close button
    float sqX = winPos.x + winWidth - sqSize - padding;
    ImVec2 closeTopLeft(sqX, sqY);
    ImVec2 closeBottomRight(sqX + sqSize, sqY + sqSize);

    ImGui::SetCursorScreenPos(closeTopLeft);
    buttons.closeBtnClicked = ImGui::InvisibleButton("##closeBtn", ImVec2(sqSize, sqSize));
    bool isHovered = ImGui::IsItemHovered();

    ImU32 bgColor = isHovered ? IM_COL32(45, 24, 30, 255) : IM_COL32(27, 29, 34, 255);
    ImU32 borderColor = isHovered ? IM_COL32(255, 65, 85, 255) : IM_COL32(42, 45, 53, 255);
    draw->AddRectFilled(closeTopLeft, closeBottomRight, bgColor, 6.0f);
    draw->AddRect(closeTopLeft, closeBottomRight, borderColor, 6.0f, 0, 1.0f);

    ImVec2 center(closeTopLeft.x + sqSize * 0.5f, closeTopLeft.y + sqSize * 0.5f);
    draw->AddLine(ImVec2(center.x - r, center.y - r), ImVec2(center.x + r, center.y + r), IM_COL32(255, 50, 70, 70), 4.0f);
    draw->AddLine(ImVec2(center.x + r, center.y - r), ImVec2(center.x - r, center.y + r), IM_COL32(255, 50, 70, 70), 4.0f);
    ImU32 redColor = IM_COL32(255, 65, 85, 255);
    draw->AddLine(ImVec2(center.x - r, center.y - r), ImVec2(center.x + r, center.y + r), redColor, 1.8f);
    draw->AddLine(ImVec2(center.x + r, center.y - r), ImVec2(center.x - r, center.y + r), redColor, 1.8f);

    // Resize button
    sqX = winPos.x + winWidth - (2 * sqSize) - 1.5f * padding;
    ImVec2 resizeTopLeft(sqX, sqY);
    ImVec2 resizeBottomRight(sqX + sqSize, sqY + sqSize);

    ImGui::SetCursorScreenPos(resizeTopLeft);
    buttons.resizeBtnClicked = ImGui::InvisibleButton("##resizeBtn", ImVec2(sqSize, sqSize));
    isHovered = ImGui::IsItemHovered();
    borderColor = isHovered ? IM_COL32(251, 0, 255, 255) : IM_COL32(42, 45, 53, 255);
    draw->AddRect(resizeTopLeft, resizeBottomRight, borderColor, 1.5f);

    //float shift = 3.0f;
    ImVec2 resizeCenter(resizeTopLeft.x + sqSize * 0.5f, resizeTopLeft.y + sqSize * 0.5f);
    //draw->AddRect(ImVec2(resizeCenter.x - r + shift, resizeCenter.y - r - shift), ImVec2(resizeCenter.x + r + shift, resizeCenter.y + r - shift), IM_COL32(101, 23, 102, 255), 6.0f);
    draw->AddRect(ImVec2(resizeCenter.x - r, resizeCenter.y - r), ImVec2(resizeCenter.x + r, resizeCenter.y + r), IM_COL32(210, 77, 255, 255), 0.0f, 2.0f);

    // Turn button
    sqX = winPos.x + winWidth - (3 * sqSize) - 2 * padding;
    ImVec2 turnTopLeft(sqX, sqY);
    ImVec2 turnBottomRight(sqX + sqSize, sqY + sqSize);

    ImGui::SetCursorScreenPos(turnTopLeft);
    buttons.turnBtnClicked = ImGui::InvisibleButton("##turnBtn", ImVec2(sqSize, sqSize));
    isHovered = ImGui::IsItemHovered();
    bgColor = isHovered ? IM_COL32(41, 77, 255, 50) : IM_COL32(27, 29, 34, 255);
    borderColor = isHovered ? IM_COL32(4, 0, 252, 255) : IM_COL32(42, 45, 53, 255);
    draw->AddRectFilled(turnTopLeft, turnBottomRight, bgColor, 6.0f);
    draw->AddRect(turnTopLeft, turnBottomRight, borderColor, 6.0f, 0, 1.0f);

    ImVec2 turnCenter(turnTopLeft.x + sqSize * 0.5f, turnTopLeft.y + sqSize * 0.5f);
    draw->AddLine(ImVec2(turnCenter.x - r, turnCenter.y), ImVec2(turnCenter.x + r, turnCenter.y), IM_COL32(0, 43, 255, 255), 2.0f);

    return buttons;

}
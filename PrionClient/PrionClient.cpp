#include <iostream>
#include <string>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <GLFW/glfw3.h>
#include "Core/AuthStorage.h"
#include "UI/Header.h"
#include "Core/AppState.h"

#pragma comment(lib, "opengl32.lib")
#pragma comment(linker, "/SUBSYSTEM:windows /ENTRY:mainCRTStartup")



int main() {
	if (!glfwInit())
		return 1;

	int windowWidth = 1200;
	int windowHeight = 800;


	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);

	std::string token = LoadToken();


	GLFWwindow* window = glfwCreateWindow(windowWidth, windowHeight, "Prion", nullptr, nullptr);

	if (!window) {
		glfwTerminate();
		return 1;
	}

	GLFWmonitor* primaryMonitor = glfwGetPrimaryMonitor();
	const GLFWvidmode* mode = glfwGetVideoMode(primaryMonitor);
	glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);

	if (mode) {
		int posX = (mode->width - windowWidth) / 2;
		int posY = (mode->height - windowHeight) / 2;

		glfwSetWindowPos(window, posX, posY);
	}

	glfwShowWindow(window);

	glfwMakeContextCurrent(window);
	glfwSwapInterval(1);

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();

	io.Fonts->AddFontFromFileTTF(
		"C:\\Windows\\Fonts\\segoeui.ttf",
		16.0f,
		nullptr,
		io.Fonts->GetGlyphRangesCyrillic()
	);


	ImGui::StyleColorsDark();
	ImGuiStyle& style = ImGui::GetStyle();
	style.WindowRounding = 8;
	style.FrameRounding = 6;
	style.FramePadding = ImVec2(10, 6);
	style.Colors[ImGuiCol_WindowBg] = ImGui::ColorConvertU32ToFloat4(IM_COL32(9, 10, 12, 255));

	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330");
	
	AppData appData;
	appData.InitApp();
	double dragOffsetX = 0, dragOffsetY = 0;
	enum class AppState { Auth, Lobby, Call };
	AppState currentState = AppState::Auth;

	while (!glfwWindowShouldClose(window)) {
		glfwWaitEventsTimeout(0.030);
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		ImGui::SetNextWindowPos(ImVec2(0, 0));
		ImGui::SetNextWindowSize(io.DisplaySize);
		ImGui::Begin("Main", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
		ImDrawList* draw = ImGui::GetWindowDrawList();
		ImVec2 winPos = ImGui::GetWindowPos();
		ImVec2 windowSize = ImGui::GetWindowSize();

		//header menu
		float headerHeight = 42.0f;
		HeaderButtons buttons = RenderHeader(headerHeight);
		//header menu end

		//reg 
		float windowWidth = 440.0f;
		float windowHeight = 550.0f;
		float xCenter = windowSize.x / 2;
		float yCenter = windowSize.y / 2;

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

		ImGui::SetCursorPos(ImVec2(xCenter - windowWidth / 2 + 10.0f, yCenter - windowHeight / 2 + 20.0f - lineHeight / 2));
		ImGui::TextColored(ImVec4(0.61f, 0.64f, 0.69f, 1.0f), "АВТОРИЗАЦИЯ");

		// header badge

		float badgeHeight = 20.0f;
		float badgeWidth = 70.0f;
		float badgePadding = (headerHeight - badgeHeight) / 2;

		ImVec2 badgeTopLeft = ImVec2(xCenter + windowWidth / 2 - 15.0f - badgeWidth, yCenter - windowHeight / 2 + badgePadding);
		ImVec2 badgeBottomRight = ImVec2(xCenter + windowWidth / 2 - 15.0f, yCenter - windowHeight / 2 + (headerHeight - badgePadding));

		//badge bg color rgba(35, 165, 90, 0.3)
		draw->AddRectFilled(badgeTopLeft, badgeBottomRight, IM_COL32(35, 165, 90, 31));
		draw->AddRect(badgeTopLeft, badgeBottomRight, IM_COL32(35, 165, 90, 77), 5);

		ImGui::SetCursorPos(ImVec2(xCenter + windowWidth / 2 - badgeWidth - 5.0f, yCenter - windowHeight / 2 - lineHeight / 2 + badgeHeight));
		ImGui::TextColored(ImVec4(0.61f, 0.64f, 0.69f, 1.0f), "v0.1 prion");



		


		//reg page end
		ImGui::SetCursorPos(ImVec2(20.0f, headerHeight + 20.0f));
		ImGui::Separator();
		ImGui::Spacing();

		ImVec2 mousePos = ImGui::GetMousePos();

		if (ImGui::IsMouseClicked(ImGuiMouseButton_Left) && mousePos.y < 40.0f && !ImGui::IsAnyItemHovered()) {
			appData.isDragging = true;
			dragOffsetX = mousePos.x;
			dragOffsetY = mousePos.y;
		}

		if (appData.isDragging) {
			if (ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
				int winX, winY;
				glfwGetWindowPos(window, &winX, &winY);
				glfwSetWindowPos(window, winX + (int)(mousePos.x - dragOffsetX), winY + (int)(mousePos.y - dragOffsetY));
			}
			else {
				appData.isDragging = false;
			}
		}

		if ((ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left) && mousePos.y < 40.0f && !ImGui::IsAnyItemHovered()) || 
			(ImGui::IsKeyPressed(ImGuiKey_F, false) && !io.WantTextInput) || buttons.resizeBtnClicked) {
			if (glfwGetWindowAttrib(window, GLFW_MAXIMIZED)) {
				glfwRestoreWindow(window);
			}
			else {
				glfwMaximizeWindow(window);
			}
			appData.isDragging = false;
		}
		
		if (buttons.closeBtnClicked)
			glfwSetWindowShouldClose(window, GLFW_TRUE);

		if (buttons.turnBtnClicked || glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
			glfwIconifyWindow(window);
		}

		ImGui::End();
		ImGui::Render();
		int display_w, display_h;
		glfwGetFramebufferSize(window, &display_w, &display_h);
		glViewport(0, 0, display_w, display_h);
		glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		glfwSwapBuffers(window);
	}

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();
	glfwDestroyWindow(window);
	glfwTerminate();
 	return 0;
}
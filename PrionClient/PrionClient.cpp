#include <iostream>
#include <string>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <GLFW/glfw3.h>
#include "UI/Header.h"
#include <asio.hpp>
#include <sodium.h>
#include <cstdio>

#pragma comment(lib, "opengl32.lib")
#pragma comment(linker, "/SUBSYSTEM:windows /ENTRY:mainCRTStartup")

import AuthView;
import AppData;
import AuthStorage;
import NetworkManager;
import AuthStorage;


int main() {

	if (GetConsoleWindow() == nullptr) {
		AllocConsole();
	}
	FILE* fp = nullptr;
	freopen_s(&fp, "CONOUT$", "w", stdout);
	freopen_s(&fp, "CONOUT$", "w", stderr);
	std::ios::sync_with_stdio(true);

	std::cout << "Console attached!" << std::endl;

	if (sodium_init() != 0)
		return 1;

	bool isConnected = NetworkManager::get().connect();
	if (!isConnected) {
		return 1;
	}

	if (!glfwInit())
		return 1;

	int windowWidth = 1200;
	int windowHeight = 800;


	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);

	std::string token = AuthStorage::get().LoadToken();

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
		"C:\\Windows\\Fonts\\segoeuib.ttf",
		16.0f,
		nullptr,
		io.Fonts->GetGlyphRangesCyrillic()
	);

	io.Fonts->AddFontFromFileTTF(
		"C:\\Windows\\Fonts\\segoeuib.ttf",
		28.0f,
		nullptr,
		io.Fonts->GetGlyphRangesCyrillic()
	);

	io.Fonts->AddFontFromFileTTF(
		"C:\\Windows\\Fonts\\seguisb.ttf",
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
	
	AppData::get().InitApp();
	double dragOffsetX = 0, dragOffsetY = 0;

	while (!glfwWindowShouldClose(window)) {
		bool isDragging;
		AppState currentState = AppData::get().appState;
		NetworkManager::get().pollCallbacks();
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

		//reg page
		if (currentState == AppState::Auth) {
			AuthView::get().RenderAuthView();
		}
		//reg page end
		ImGui::SetCursorPos(ImVec2(20.0f, headerHeight + 20.0f));
		ImGui::Separator();
		ImGui::Spacing();

		ImVec2 mousePos = ImGui::GetMousePos();

		if (ImGui::IsMouseClicked(ImGuiMouseButton_Left) && mousePos.y < 40.0f && !ImGui::IsAnyItemHovered()) {
			AppData::get().isDragging = true;
			dragOffsetX = mousePos.x;
			dragOffsetY = mousePos.y;
		}

		if (AppData::get().isDragging) {
			if (ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
				int winX, winY;
				glfwGetWindowPos(window, &winX, &winY);
				glfwSetWindowPos(window, winX + (int)(mousePos.x - dragOffsetX), winY + (int)(mousePos.y - dragOffsetY));
			}
			else {
				AppData::get().isDragging = false;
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
			AppData::get().isDragging = false;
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
	NetworkManager::get().stop();
 	return 0;
}
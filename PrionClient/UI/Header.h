#pragma once
#include <imgui.h>

struct HeaderButtons {
	bool closeBtnClicked = false;
	bool resizeBtnClicked = false;
	bool turnBtnClicked = false;
};

HeaderButtons RenderHeader(float headerHeight = 42.0f);

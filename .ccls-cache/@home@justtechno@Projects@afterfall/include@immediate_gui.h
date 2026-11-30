#pragma once
#include <raylib.h>

typedef struct {
	Rectangle rect;
	Vector2 pos;
	Texture2D tex;
	Texture2D tex_hover;
	Font font;
	const char *text;
} imgui_button;

bool imgui_dbutton(imgui_button b);

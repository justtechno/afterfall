#pragma once
#include <raylib.h>

typedef struct {
	Rectangle rect;
	Vector2 pos;
	Texture2D tex;
	Texture2D tex_hover;
} imgui_button;

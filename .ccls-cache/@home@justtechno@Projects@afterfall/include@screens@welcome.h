#pragma once
#include <raylib.h>
#include <helper.h>


typedef struct {
	ticker timer;
	ticker move_timer;
	direction dir;
	bool text_visible;
	int logo_offset;
	Font font;
} welcome_screen_state;
void draw_scene_greet(Texture2D logo, Texture2D bg, Font font, welcome_screen_state *s);

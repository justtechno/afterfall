#pragma once
#include <raylib.h>
#include <helper.h>
#include <game/game_main.h>

typedef struct {
	ticker timer;
	int logo_offset;
	direction logo_dir;
} gameover_state;

void draw_gameover(Font font, Texture2D label, Texture2D bg, gameover_state *s);
void gameover(entity *player);

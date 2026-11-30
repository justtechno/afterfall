#pragma once 
#include <raylib.h>
#include <helper.h>

typedef struct {
	ticker timer;
	ticker move_timer;
	direction dir;
	int logo_offset;
} mainmenu_state;
void mainmenu(Texture2D logo, Texture2D bg, Font font, mainmenu_state *s);

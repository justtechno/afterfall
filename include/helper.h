#pragma once
#include <raylib.h>
#include <stdlib.h>


typedef unsigned const char embed;
typedef struct {
	float update;
	float tick;
} ticker;
typedef enum {
	DIR_UP,
	DIR_DOWN,
	DIR_LEFT,
	DIR_RIGHT
} direction;
typedef enum {
	SCENE_LOGO,
	SCENE_MAINMENU,
	SCENE_SETTINGS,
	SCENE_CREDITS,
	SCENE_GAME,
	SCENE_GAMEOVER,
	SCENE_BEGINNING,
	SCENE_ENDING,
} scene;
typedef struct {
	scene current_scene;
} gamestate;
extern bool should_quit;
extern gamestate state;
Texture2D load_texture(embed e[], size_t n);
Vector2 get_screen_center();
Vector2 get_screen_center_texture(Texture2D t);

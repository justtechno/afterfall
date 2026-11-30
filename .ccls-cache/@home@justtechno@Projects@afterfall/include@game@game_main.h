#pragma once
#include <raylib.h>
#include <helper.h>

typedef enum {
	STATE_IDLE_RIGHT,
	STATE_IDLE_LEFT,
	STATE_WALK_LEFT,
	STATE_WALK_RIGHT,
	STATE_JUMP_LEFT,
	STATE_JUMP_RIGHT
} entity_state;


typedef struct {
	Texture2D idle[5];
	Texture2D walk[5];
	Texture2D jump[5];
	Rectangle hitbox;
	entity_state state;
	int current_frame;
	float speed;
	float gravity;
	ticker timer;
	ticker walk_timer;
	ticker jump_timer;
	ticker sprint_kd;
	ticker gravity_timer;
	bool can_jump;
	bool is_grounded;
	Vector2 pos;
} entity;

typedef struct {
	Texture2D texture;
	Rectangle size;
	bool damagable;
} block;

void game_iterate(Camera2D *cam, entity *player, Texture2D tile, Texture2D deadly, Texture2D deadly2, Font font);
extern Vector2 checkpoint;

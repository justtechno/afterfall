#pragma once
#include <raylib.h>
#include <helper.h>
#include <game/game_main.h>

typedef struct {
	Vector2 posi;
	int steps_last;
  ticker timer_move;
	direction dir;
} punch;

bool move_punch(punch *p);
punch spawn_punch(entity *e);

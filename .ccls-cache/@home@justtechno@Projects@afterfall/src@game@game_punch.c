#include <game/game_punch.h>
#include <game/game_main.h>
#include <raylib.h>
#include <helper.h>

punch spawn_punch(entity *e) {
	punch punch;
	punch.posi = e->pos;
	punch.steps_last = 20;
	punch.timer_move = (ticker){
		.tick = 0.0f,
		.update = 0.01f
	};
	if (e->state == STATE_IDLE_RIGHT || e->state == STATE_WALK_RIGHT || e->state == STATE_JUMP_LEFT) {
		punch.dir = DIR_RIGHT;
	} else if (e->state == STATE_IDLE_LEFT || e->state == STATE_WALK_LEFT || e->state == STATE_JUMP_LEFT) {
		punch.dir = DIR_LEFT;
	}
	return punch;
}

bool move_punch(punch *p) {
	if (p->steps_last <= 0) {
		return false;
	}
	if (p->timer_move.tick < p->timer_move.update) {
		p->timer_move.tick += GetFrameTime();
	} else {
		p->timer_move.tick = 0;
		p->posi.x += 2;
		p->steps_last--; 
	}
	return true;
}

#include <raylib.h>
#include <game/game_main.h>

void entity_gravitate(entity *e) {
	if (e->gravity_timer.tick < e->gravity_timer.update) {
		e->gravity_timer.tick += GetFrameTime();
	} else {
		e->gravity_timer.tick = 0.0f;
		e->pos.y += e->gravity;
		if (!e->is_grounded) {
			e->pos.y += 1.0f;
		}
	}
}

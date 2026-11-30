#include <raylib.h>
#include <screens/game_over.h>
#include <game/game_main.h>

void gameover(entity *player) {
	state.current_scene = SCENE_GAMEOVER;
	player->pos = (Vector2){.x = GetScreenWidth() / 2 - player->idle[0].width / 2, .y = 100},
	player->hitbox = (Rectangle){.x = player->pos.x, .y = player->pos.y, .width = player->idle[0].width, .height = player->idle[0].height};
}

void draw_gameover(Font font, Texture2D label, Texture2D bg, gameover_state *s) { 
	if (GetKeyPressed()) {
		state.current_scene = SCENE_GAME;
	}
	// label movement
	if (s->timer.tick < s->timer.update) {
		// timer
		s->timer.tick += GetFrameTime();
	} else {	
		s->timer.tick = 0.0f;
		switch (s->logo_dir) {
			case DIR_UP:
				s->logo_offset++;
				break;
			case DIR_DOWN:
				s->logo_offset--;
				break;
			case DIR_LEFT:
				break;
			case DIR_RIGHT:
				break;
		}
		if (s->logo_dir == DIR_UP && s->logo_offset > 10) {
			s->logo_dir = DIR_DOWN;
		} else if (s->logo_dir == DIR_DOWN && s->logo_offset < -10) {
			s->logo_dir = DIR_UP;
		}
	}

	// rendering
	BeginDrawing();	
		ClearBackground((Color){70, 55, 60, 0});
		DrawTexture(bg, 0.0f, 0.0f, WHITE);
		DrawTextureEx(label, (Vector2){.x = get_screen_center_texture(label).x, .y = 100 + s->logo_offset}, 0.0f, 5.0f, WHITE);
		DrawTextEx(font, "You died", (Vector2){.x = GetScreenWidth() / 2 - MeasureTextEx(font, "You died", 30.0f, 1.0f).x / 2, .y = GetScreenHeight() - 100}, 30.0f, 1.0f, WHITE);
		DrawTextEx(font, "Press any key to try again", (Vector2){.x = GetScreenWidth() / 2 - MeasureTextEx(font, "Press any key to try again", 30.0f, 1.0f).x / 2, .y = GetScreenHeight() - 100 + MeasureTextEx(font, "You died", 30.0f, 1.0f).y + 10}, 30.0f, 1.0f, WHITE);
	EndDrawing();
}

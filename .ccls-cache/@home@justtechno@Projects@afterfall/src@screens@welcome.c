#include <raylib.h>
#include <helper.h>
#include <screens/welcome.h>

void draw_scene_greet(Texture2D logo, Texture2D bg, Font font, welcome_screen_state *s) {
	// ===== state update logics =====
	  
	// text
	if (s->timer.tick < s->timer.update) {
		// timer
		s->timer.tick += GetFrameTime();
	} else {
		// update
		s->text_visible = !s->text_visible;
		s->timer.tick = 0;
	}

	// logo movement
	if (s->move_timer.tick < s->move_timer.update) {		
		// timer
		s->move_timer.tick += GetFrameTime();
	} else {
		s->move_timer.tick = 0;
		switch (s->dir) {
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
		if (s->dir == DIR_UP && s->logo_offset > 10) {
			s->dir = DIR_DOWN;
		} else if (s->dir == DIR_DOWN && s->logo_offset < -10) {
			s->dir = DIR_UP;
		}
	}

	// ===== rendering =====
	BeginDrawing();
		ClearBackground(BLACK);
		DrawTexture(bg, 0.0f, 0.0f, WHITE);
		DrawTextureEx(logo, (Vector2){.x = get_screen_center_texture(logo).x, .y = get_screen_center_texture(logo).y + s->logo_offset}, 0.0f, 5.0f, WHITE);
		if (s->text_visible) {
			DrawTextEx(font, "Press enter to continue", (Vector2){.x = GetScreenWidth() / 2 - MeasureTextEx(font, "Press enter to continue", 40.0f, 1.0f).x / 2, .y = GetScreenHeight() - 100}, 40.0f, 1.0f, WHITE);
		}
	EndDrawing();
}

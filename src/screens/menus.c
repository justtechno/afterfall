#include <raylib.h>
#define RAYGUI_IMPLEMENTATION
#include <raygui.h>
#include <helper.h>
#include <screens/menus.h>
#include <screens/beginning_cutscene.h>

void mainmenu(Texture2D logo, Texture2D bg, Font font, mainmenu_state *s) {
	
	// styles
	GuiSetStyle(DEFAULT, TEXT_SIZE, 40);
	GuiSetStyle(DEFAULT, BASE_COLOR_NORMAL, 0x544040ff);
	GuiSetStyle(DEFAULT, BASE_COLOR_FOCUSED, 0x665050ff);
	GuiSetStyle(DEFAULT, BASE_COLOR_PRESSED, 0x776060ff);
	GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0xccccccff);
	GuiSetStyle(DEFAULT, TEXT_COLOR_FOCUSED, 0xddddddff);
	GuiSetStyle(DEFAULT, TEXT_COLOR_PRESSED, 0xffffffff);
	GuiSetStyle(DEFAULT, BORDER_COLOR_NORMAL, 0x281e1eff);
	GuiSetStyle(DEFAULT, BORDER_COLOR_FOCUSED, 0x352a2aff);
	GuiSetStyle(DEFAULT, BORDER_COLOR_PRESSED, 0x392a2aff);
	GuiSetFont(font);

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
		}
		if (s->dir == DIR_UP && s->logo_offset > 10) {
			s->dir = DIR_DOWN;
		} else if (s->dir == DIR_DOWN && s->logo_offset < -10) {
			s->dir = DIR_UP;
		}
	}

	
	// render & logics
	BeginDrawing();
		ClearBackground(BLACK);	
		DrawTexture(bg, 0.0f, 0.0f, WHITE);
		DrawTextureEx(logo, (Vector2){.x = get_screen_center_texture(logo).x, .y = 10 + s->logo_offset}, 0.0f, 5.0f, WHITE);
	
		// ui logics
		if (GuiButton((Rectangle){.height = 64, .width = 256, .x = GetScreenWidth() / 2 - 128, .y = GetScreenHeight() / 2 - 30}, "Play")) {
			state.current_scene = SCENE_BEGINNING;
		}

		if (GuiButton((Rectangle){.height = 64, .width = 256, .x = GetScreenWidth() / 2 - 128, .y = GetScreenHeight() / 2 + 34}, "Credits")) {
			state.current_scene = SCENE_CREDITS;
		}


		if (GuiButton((Rectangle){.height = 64, .width = 256, .x = GetScreenWidth() / 2 - 128, .y = GetScreenHeight() / 2 + 94}, "Quit")) {
			should_quit = true;
		}
	EndDrawing();
}

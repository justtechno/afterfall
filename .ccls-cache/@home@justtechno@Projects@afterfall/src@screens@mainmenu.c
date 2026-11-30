#include <raylib.h>
#include <helper.h>
#include <immediate_gui.h>

void draw_menu(imgui_button play, imgui_button credits, imgui_button settings, imgui_button quit) {
	BeginDrawing();
		ClearBackground(BLACK);
		imgui_dbutton(play);
		imgui_dbutton(credits);
		imgui_dbutton(settings);
		imgui_dbutton(quit);
	EndDrawing();
}

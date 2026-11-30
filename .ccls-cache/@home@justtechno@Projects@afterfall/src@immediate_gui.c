#include <raylib.h>
#include <immediate_gui.h>

bool imgui_dbutton(imgui_button b) {
	DrawTextureRec(b.tex, b.rect, b.pos, WHITE);
	Vector2 textsize = MeasureTextEx(b.font, b.text, 30.0f, 1.0f);
	Vector2 textpos = {
		.x = b.pos.x + (b.rect.x - textsize.x) / 2.0f,
		.y = b.pos.y + (b.rect.y - textsize.y)/ 2.0f,
	};
	DrawTextEx(b.font, b.text, textpos, 30.0f, 1.0f, WHITE);
	return false;
}

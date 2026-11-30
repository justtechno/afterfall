#include <raylib.h>

bool draw_cutscene(int scene, Texture2D *s, char **t, Font font) {
	BeginDrawing();
	ClearBackground(BLACK);
		DrawTexture(s[scene], 0.0f, 0.0f, WHITE);
		DrawTextEx(font, t[scene], (Vector2){.x = GetScreenWidth() / 2 - MeasureTextEx(font, t[scene], 20.0f, 1.0f).x / 2, .y = GetScreenHeight() - 100}, 20.0f, 1.0f, WHITE);
	EndDrawing();
	if (IsKeyPressed(KEY_ENTER)) {
		return true;
	}
	return false;
}

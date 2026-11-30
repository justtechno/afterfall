#include <raylib.h>

void credits(Font font, Texture2D bg) {
	BeginDrawing();
		ClearBackground(BLACK);
		DrawTexture(bg, 0.0f, 0.0f, WHITE);
		DrawTextEx(font, "CREDITS", (Vector2){.x = GetScreenWidth() / 2 - MeasureTextEx(font, "CREDITS", 40.0f, 1.0f).x / 2, .y = 10}, 40.0f, 1.0f, WHITE);
		DrawTextEx(font, "Third-party resources/tools:", (Vector2){.x = GetScreenWidth() / 2 - MeasureTextEx(font, "Third-party resources/tools:", 30.0f, 1.0f).x / 2, .y = MeasureTextEx(font, "CREDITS", 40.0f, 1.0f).y + 10}, 30.0f, 1.0f, WHITE);
		DrawTextEx(font, "Raylib(by raysan5/raytech) - library that used as game framework\n\nRaygui(by raysan5/raytech) - library used to implement all the main menu and other UI elements\n\nKrita(by krita/kde foundation) - A graphical editor used to make sprites by me\n\nPix cyrilic(by lotva) - A font used in game", (Vector2){.x = 10, .y = MeasureTextEx(font, "CREDITS", 40.0f, 1.0f).y + MeasureTextEx(font, "Third-party resources", 30.0f, 1.0f).y + 20}, 20.0f, 1.0f, WHITE);
		DrawTextEx(font, "Developers:", (Vector2){.x = GetScreenWidth() / 2 - MeasureTextEx(font, "Developers:", 30.0f, 1.0f).x / 2, .y = MeasureTextEx(font, "CREDITS", 40.0f, 1.0f).y + MeasureTextEx(font, "Third-party resources", 30.0f, 1.0f).y + MeasureTextEx(font, "Raylib(by raysan5/raytech) - library that used as game framework\n\nRaygui(by raysan5/raytech) - library used to implement all the main menu and other UI elements\n\nKrita(by krita/kde foundation) - A graphical editor used to make sprites by me\n\nPix cyrilic(by lotva) - A font used in game", 20.0f, 1.0f).y + 30}, 30.0f, 1.0f, WHITE);
		DrawTextEx(font, "justtechno - the one and only dev, i have not a team :D", (Vector2){.x = 10, .y = MeasureTextEx(font, "CREDITS", 40.0f, 1.0f).y + MeasureTextEx(font, "Third-party resources", 30.0f, 1.0f).y + MeasureTextEx(font, "Raylib(by raysan5/raytech) - library that used as game framework\n\nRaygui(by raysan5/raytech) - library used to implement all the main menu and other UI elements\n\nKrita(by krita/kde foundation) - A graphical editor used to make sprites by me\n\nPix cyrilic(by lotva) - A font used in game", 20.0f, 1.0f).y + MeasureTextEx(font, "Developers:", 20.0f, 1.0f).y + 50}, 20.0f, 1.0f, WHITE);
	EndDrawing();

}

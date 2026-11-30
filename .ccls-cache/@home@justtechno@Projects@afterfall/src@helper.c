#include <raylib.h>
#include <helper.h>
#include <stddef.h>

Texture2D load_texture(embed e[], size_t n) {
	Image io = LoadImageFromMemory(".png", e, n);
	Texture2D r = LoadTextureFromImage(io);
	UnloadImage(io);
	return r;
}

Vector2 get_screen_center() {
	return (Vector2){.x = GetScreenWidth() / 2, .y = GetScreenHeight() / 2};
}

Vector2 get_screen_center_texture(Texture2D t) {
	return (Vector2){.x = get_screen_center().x / 2 - t.width / 2, .y = get_screen_center().y / 2 - t.height / 2};
}

#include <raylib.h>
#include <screens/welcome.h>
#include <screens/menus.h>
#include <screens/credits.h>
#include <screens/game_over.h>
#include <screens/beginning_cutscene.h>
#include <game/game_main.h>
#include <helper.h>
#include <stdlib.h>

bool should_quit = false;
Vector2 initial_size = (Vector2){.x = 1024, .y = 512};
gamestate state = {
	.current_scene = SCENE_LOGO,
};

int main() {	
	// window initialization
	InitWindow(initial_size.x, initial_size.y, "afterflame");
	SetTargetFPS(60);
	SetExitKey(0);

	// textures loading
	Texture2D bs1 = load_texture((embed[]){
#embed "../assets/sprites/png/scenes/begining/begining_1.png"
		}, sizeof((embed[]){
#embed "../assets/sprites/png/scenes/begining/begining_1.png"
		  }));
	Texture2D bs2 = load_texture((embed[]){
#embed "../assets/sprites/png/scenes/begining/begining_2.png"
		}, sizeof((embed[]){
#embed "../assets/sprites/png/scenes/begining/begining_2.png"
		  }));
	Texture2D bs3 = load_texture((embed[]){
#embed "../assets/sprites/png/scenes/begining/begining_3.png"
		}, sizeof((embed[]){
#embed "../assets/sprites/png/scenes/begining/begining_3.png"
		  }));
	Texture2D bs4 = load_texture((embed[]){
#embed "../assets/sprites/png/scenes/begining/begining_4.png"
		}, sizeof((embed[]){
#embed "../assets/sprites/png/scenes/begining/begining_4.png"
		  }));
	Texture2D es1 = load_texture((embed[]){
#embed "../assets/sprites/png/scenes/ending/ending_1.png"
		}, sizeof((embed[]){
#embed "../assets/sprites/png/scenes/ending/ending_1.png"
		  }));
	Texture2D es2 = load_texture((embed[]){
#embed "../assets/sprites/png/scenes/ending/ending_2.png"
		}, sizeof((embed[]){
#embed "../assets/sprites/png/scenes/ending/ending_2.png"
		  }));
	Texture2D es3 = load_texture((embed[]){
#embed "../assets/sprites/png/scenes/ending/ending_3.png"
		}, sizeof((embed[]){
#embed "../assets/sprites/png/scenes/ending/ending_3.png"
		  }));
	Texture2D es4 = load_texture((embed[]){
#embed "../assets/sprites/png/scenes/ending/ending_4.png"
		}, sizeof((embed[]){
#embed "../assets/sprites/png/scenes/ending/ending_4.png"
		  }));
	Texture2D logo = load_texture((embed[]){
#embed "../assets/sprites/png/menu/greeting/logo.png"
		}, sizeof((embed[]){
#embed "../assets/sprites/png/menu/greeting/logo.png"
		  }));
	Texture2D lava = load_texture((embed[]){
#embed "../assets/sprites/png/game/lava.png"
		}, sizeof((embed[]){
#embed "../assets/sprites/png/game/lava.png"
		  }));
	Texture2D spikes = load_texture((embed[]){
#embed "../assets/sprites/png/game/spikes.png"
		}, sizeof((embed[]){
#embed "../assets/sprites/png/game/spikes.png"
		  }));
	Texture2D bg2 = load_texture((embed[]){
#embed "../assets/sprites/png/menu/gameover/bg.png"
		}, sizeof((embed[]){
#embed "../assets/sprites/png/menu/gameover/bg.png"
		  }));
	Texture2D bg = load_texture((embed[]){
#embed "../assets/sprites/png/menu/greeting/bg.png"
		}, sizeof((embed[]){
#embed "../assets/sprites/png/menu/greeting/bg.png"
		  }));
	Texture2D tile = load_texture((embed[]){
#embed "../assets/sprites/png/game/tile.png"
		}, sizeof((embed[]){
#embed "../assets/sprites/png/game/tile.png"
		  }));
	Texture2D gameover_label = load_texture((embed[]){
#embed "../assets/sprites/png/menu/gameover/title.png"
		}, sizeof((embed[]){
#embed "../assets/sprites/png/menu/gameover/title.png"
		  }));

	// font loading
	const char *alphabet = 
	" !\"#$%&'()*+,-./0123456789:;<=>?@"
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`"
    "abcdefghijklmnopqrstuvwxyz{|}~"
    "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ"
    "абвгдеёжзийклмнопрстуфхцчшщъыьэюя«»—№";
	int count = 0;
	int *cp = LoadCodepoints(alphabet, &count);	
	const Font pix_cyrilic = LoadFontFromMemory(".ttf", (embed[]){
#embed "../assets/fonts/third-party/pix-cyrillic/PixCyrillic.ttf"
		}, sizeof((embed[]){
#embed "../assets/fonts/third-party/pix-cyrillic/PixCyrillic.ttf"
		  }), 16, cp, count);

	// states
	welcome_screen_state wss = {
	  .logo_offset = 0,
	  .text_visible = true,
	  .timer = {
		.tick = 0.0f,
		.update = 0.5f
	  },
	  .move_timer = {
		.tick = 0.0f,
		.update = 0.1f,
	  },
	  .dir = DIR_DOWN
	};
	
	mainmenu_state mms = {
	  .logo_offset = 0,
	  .timer = {
		.tick = 0.0f,
		.update = 0.5f
	  },
	  .move_timer = {
		.tick = 0.0f,
		.update = 0.1f,
	  },
	  .dir = DIR_DOWN
	};

	entity player = {
		.idle = {
		  load_texture((embed[]){
#embed "../assets/sprites/png/player/player_idle_1.png"
			}, sizeof((embed[]){
#embed "../assets/sprites/png/player/player_idle_1.png"
			})),
		  load_texture((embed[]){
#embed "../assets/sprites/png/player/player_idle_2.png"
			}, sizeof((embed[]){
#embed "../assets/sprites/png/player/player_idle_2.png"
			})),
		  load_texture((embed[]){
#embed "../assets/sprites/png/player/player_idle_3.png"
			}, sizeof((embed[]){
#embed "../assets/sprites/png/player/player_idle_3.png"
			})),
		  load_texture((embed[]){
#embed "../assets/sprites/png/player/player_idle_4.png"
			}, sizeof((embed[]){
#embed "../assets/sprites/png/player/player_idle_4.png"
			})),
		  load_texture((embed[]){
#embed "../assets/sprites/png/player/player_idle_5.png"
			}, sizeof((embed[]){
#embed "../assets/sprites/png/player/player_idle_5.png"
			}))},
		  .walk = {
		  load_texture((embed[]){
#embed "../assets/sprites/png/player/player_walk_1.png"
			}, sizeof((embed[]){
#embed "../assets/sprites/png/player/player_walk_1.png"
			})),
		  load_texture((embed[]){
#embed "../assets/sprites/png/player/player_walk_2.png"
			}, sizeof((embed[]){
#embed "../assets/sprites/png/player/player_walk_2.png"
			})),
		  load_texture((embed[]){
#embed "../assets/sprites/png/player/player_walk_3.png"
			}, sizeof((embed[]){
#embed "../assets/sprites/png/player/player_walk_3.png"
			})),
		  load_texture((embed[]){
#embed "../assets/sprites/png/player/player_walk_4.png"
			}, sizeof((embed[]){
#embed "../assets/sprites/png/player/player_walk_4.png"
			})),
		  load_texture((embed[]){
#embed "../assets/sprites/png/player/player_walk_5.png"
			}, sizeof((embed[]){
#embed "../assets/sprites/png/player/player_walk_5.png"
			}))},
		  .jump = {
		  load_texture((embed[]){
#embed "../assets/sprites/png/player/player_jump_1.png"
			}, sizeof((embed[]){
#embed "../assets/sprites/png/player/player_jump_1.png"
			})),
		  load_texture((embed[]){
#embed "../assets/sprites/png/player/player_jump_2.png"
			}, sizeof((embed[]){
#embed "../assets/sprites/png/player/player_jump_2.png"
			})),
		  load_texture((embed[]){
#embed "../assets/sprites/png/player/player_jump_3.png"
			}, sizeof((embed[]){
#embed "../assets/sprites/png/player/player_jump_3.png"
			})),
		  load_texture((embed[]){
#embed "../assets/sprites/png/player/player_jump_4.png"
			}, sizeof((embed[]){
#embed "../assets/sprites/png/player/player_jump_4.png"
			})),
		  load_texture((embed[]){
#embed "../assets/sprites/png/player/player_jump_5.png"
			}, sizeof((embed[]){
#embed "../assets/sprites/png/player/player_jump_5.png"
			}))},
		  .timer = {
			  .update = 0.8f,
			  .tick = 0.0f,
		  },
		  .walk_timer = {
			  .update = 0.2f,
			  .tick = 0.0f,
		  },
		  .gravity_timer = {
			  .update = 0.01f,
			  .tick = 0.0f,
		  },
		  .pos = (Vector2){.x = GetScreenWidth() / 2 - player.idle[0].width / 2, .y = 100},
		  .hitbox = {.x = player.pos.x, .y = player.pos.y, .width = player.idle[0].width, .height = player.idle[0].height},
		  .speed = 4.5f,
		  .can_jump = true,
		  .gravity = 5.0f,
		  .is_grounded = false,
	};

	
	Camera2D camera = {
		.offset = {.x = GetScreenWidth() / 2, .y = GetScreenHeight() / 2},
		.rotation = 0,
		.target = player.pos,
		.zoom = 1.0f
	};

	gameover_state gos = {
		.logo_dir = DIR_DOWN,
		.logo_offset = 0,
		.timer = {
			.update = 0.1f,
			.tick = 0.0f,
		}
	};

	// game loop
	while (!WindowShouldClose() && !should_quit) {	
		// debuging scene changer
		#ifdef DEBUG
		if (IsKeyPressed(KEY_F1)) { state.current_scene = SCENE_LOGO; }
		if (IsKeyPressed(KEY_F2)) { state.current_scene = SCENE_GAME; }
		if (IsKeyPressed(KEY_F3)) { state.current_scene = SCENE_MAINMENU; }
		if (IsKeyPressed(KEY_F4)) { state.current_scene = SCENE_CREDITS; }
		if (IsKeyPressed(KEY_F5)) { state.current_scene = SCENE_SETTINGS; }
		if (IsKeyPressed(KEY_F6)) { state.current_scene = SCENE_GAMEOVER; }
		#endif
		switch (state.current_scene) {
			case SCENE_LOGO:
				if (IsKeyPressed(KEY_ENTER)) { state.current_scene = SCENE_MAINMENU; }
					draw_scene_greet(logo, bg, pix_cyrilic, &wss);
				break;
			case SCENE_GAME:
				game_iterate(&camera, &player, tile, lava, spikes, pix_cyrilic);
				break;
			case SCENE_MAINMENU:
				mainmenu(logo, bg, pix_cyrilic, &mms);
				break;
			case SCENE_CREDITS:
				if (IsKeyPressed(KEY_ESCAPE)) { state.current_scene = SCENE_MAINMENU; }
				credits(pix_cyrilic, bg);
				break;
			case SCENE_GAMEOVER:
				draw_gameover(pix_cyrilic, gameover_label, bg2, &gos);
				break;
			case SCENE_SETTINGS:
				break;
			case SCENE_BEGINNING:
				int counter = 0;
				char *content[] = {"The erecyr planet, 1986 year(equals to 2014 on earth)", "An inhabitant of erecyr just walked around mountains", "He falled into hole", "He tried to help but nobody heart"};
				while (counter < 4) {
					if (draw_cutscene(counter, (Texture2D[]){bs1, bs2, bs3, bs4}, content, pix_cyrilic)) {
						counter++;
					}
				}
				state.current_scene = SCENE_GAME;
				break;
			case SCENE_ENDING:
				int ending_counter = 0;
				char *ending_content[] = {"After hard journey around underground he left the hole", "He came back to his home", "And continued to live basic life", "Happy end!!!"};
				while (ending_counter < 4) {
					if (draw_cutscene(ending_counter, (Texture2D[]){es1, es2, es3, es4}, ending_content, pix_cyrilic)) {
						ending_counter++;
					}
				}
				break;
		}
	}
	CloseWindow();
}

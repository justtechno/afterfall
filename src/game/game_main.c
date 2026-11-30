#include <raylib.h>
#include <helper.h>
#include <game/game_main.h>
#include <game/game_gravity.h>
#include <screens/game_over.h>
#include <stdio.h>


void draw_entity(entity *e) {
	// updating logic
	if (e->state == STATE_WALK_RIGHT || e->state == STATE_WALK_LEFT) {
		if (e->walk_timer.tick < e->walk_timer.update) {		
			e->walk_timer.tick += GetFrameTime();
		} else {
			e->walk_timer.tick = 0;
			if (e->current_frame < 4) {
				e->current_frame++;
			} else {
				e->current_frame = 0;
			}
		}
	} else if (e->state == STATE_IDLE_LEFT || e->state == STATE_IDLE_RIGHT) {
		if (e->timer.tick < e->timer.update) {		
			e->timer.tick += GetFrameTime();
		} else {
			e->timer.tick = 0;
			if (e->current_frame < 4) {
				e->current_frame++;
			} else {
				e->current_frame = 0;
			}
		}
	} 	
	// rendering
	switch (e->state) {
		case STATE_IDLE_RIGHT:
			DrawTexturePro(e->idle[e->current_frame], (Rectangle){.x = 0, .y = 0, .width = e->idle[e->current_frame].width, .height = e->idle[e->current_frame].height}, (Rectangle){.x = e->pos.x, .y = e->pos.y, .width = e->idle[e->current_frame].width * 4.0f, .height = e->idle[e->current_frame].height * 4.0f}, (Vector2){.x = 0, .y = 0}, 0.0f, WHITE);
			break;
		case STATE_IDLE_LEFT:
			DrawTexturePro(e->idle[e->current_frame], (Rectangle){.x = 0, .y = 0, .width = -e->idle[e->current_frame].width, .height = e->idle[e->current_frame].height}, (Rectangle){.x = e->pos.x, .y = e->pos.y, .width = e->idle[e->current_frame].width * 4.0f, .height = e->idle[e->current_frame].height * 4.0f}, (Vector2){.x = 0, .y = 0}, 0.0f, WHITE);
			break;
		case STATE_WALK_LEFT:
			DrawTexturePro(e->walk[e->current_frame], (Rectangle){.x = 0, .y = 0, .width = -e->walk[e->current_frame].width, .height = e->walk[e->current_frame].height}, (Rectangle){.x = e->pos.x, .y = e->pos.y, .width = e->walk[e->current_frame].width * 4.0f, .height = e->walk[e->current_frame].height * 4.0f}, (Vector2){.x = 0, .y = 0}, 0.0f, WHITE);
			break;
		case STATE_WALK_RIGHT:
			DrawTexturePro(e->walk[e->current_frame], (Rectangle){.x = 0, .y = 0, .width = e->walk[e->current_frame].width, .height = e->walk[e->current_frame].height}, (Rectangle){.x = e->pos.x, .y = e->pos.y, .width = e->walk[e->current_frame].width * 4.0f, .height = e->walk[e->current_frame].height * 4.0f}, (Vector2){.x = 0, .y = 0}, 0.0f, WHITE);
			break;
		case STATE_JUMP_LEFT:
			DrawTexturePro(e->jump[e->current_frame], (Rectangle){.x = 0, .y = 0, .width = -e->jump[e->current_frame].width, .height = e->jump[e->current_frame].height}, (Rectangle){.x = e->pos.x, .y = e->pos.y, .width = e->jump[e->current_frame].width * 4.0f, .height = e->jump[e->current_frame].height * 4.0f}, (Vector2){.x = 0, .y = 0}, 0.0f, WHITE);
			break;
		case STATE_JUMP_RIGHT:
			DrawTexturePro(e->jump[e->current_frame], (Rectangle){.x = 0, .y = 0, .width = e->jump[e->current_frame].width, .height = e->jump[e->current_frame].height}, (Rectangle){.x = e->pos.x, .y = e->pos.y, .width = e->jump[e->current_frame].width * 4.0f, .height = e->jump[e->current_frame].height * 4.0f}, (Vector2){.x = 0, .y = 0}, 0.0f, WHITE);
			break;
	}
}

void draw_block(block b) {
	DrawTexturePro(b.texture, (Rectangle){.x = 0, .y = 0, .width = b.texture.width, .height = b.texture.height}, (Rectangle){.x = b.size.x, .y = b.size.y, .height = b.size.height, .width = b.size.width}, (Vector2){.x = 0, .y = 0}, 0.0f, WHITE);
}

void move_entity(direction d, entity *e) {
	switch (d) {
		case DIR_LEFT:
			e->pos.x -= e->speed;
			e->hitbox.x -= e->speed;
			break;
		case DIR_RIGHT:
			e->pos.x += e->speed;
			e->hitbox.x += e->speed;
			break;
		case DIR_UP:
			break;
		case DIR_DOWN:
			break;
	}
}


void game_iterate(Camera2D *cam, entity *player, Texture2D tile, Texture2D deadly, Texture2D deadly2, Font font) {
	// camera sync	
	cam->target = player->pos;


	// control logics
	
	// movement
	if (IsKeyDown(KEY_A)) { 
		if (player->is_grounded) {
			player->state = STATE_WALK_LEFT;
		}
		if (player->state == STATE_JUMP_RIGHT) {	
			player->state = STATE_JUMP_LEFT;
		}
		move_entity(DIR_LEFT, player); 
	}
	if (IsKeyDown(KEY_D)) { 
		if (player->is_grounded) {
			player->state = STATE_WALK_RIGHT;
		}
		if (player->state == STATE_JUMP_LEFT) {	
			player->state = STATE_JUMP_RIGHT;
		}
		move_entity(DIR_RIGHT, player);
	}

	// speed up
	if (IsKeyDown(KEY_Z)) {
		player->can_jump = false;
		player->gravity = 6.5f;
		if (player->speed < 8.5f) {
			player->speed += 0.5;
		}
	} else {
		player->can_jump = true;
		if (player->speed > 4.5f) {
			player->speed -= 0.5;
		}
	}
	
	if (IsKeyPressed(KEY_SPACE) && player->is_grounded) {
		if (player->can_jump) {
			if (player->state == STATE_IDLE_LEFT || player->state == STATE_WALK_LEFT) {
				player->state = STATE_JUMP_LEFT;
			} else if (player->state == STATE_IDLE_RIGHT || player->state == STATE_WALK_RIGHT) {	
				player->state = STATE_JUMP_RIGHT;
			}
			if (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)) {	
				player->current_frame = 0;
				player->is_grounded = false;
				player->gravity = -10.0f;
				player->gravity_timer.tick = player->gravity_timer.update;
			} else {
				player->current_frame = 0;
				player->is_grounded = false;
				player->gravity = -16.0f;
				player->gravity_timer.tick = player->gravity_timer.update;
			}
		}
	}
	
	if (IsKeyUp(KEY_A) && IsKeyUp(KEY_D)) {
		if (player->state == STATE_WALK_RIGHT) {
			player->state = STATE_IDLE_RIGHT;
		} else if (player->state == STATE_WALK_LEFT) {
			player->state = STATE_IDLE_LEFT;
		}
	}
	
	// some data
	block blocks[] = {
		(block){.texture = tile,    .size = (Rectangle){.width = 1000,      .height = tile.height * 4, .y = 300,  .x = 0    }, .damagable = false, },
		(block){.texture = tile,    .size = (Rectangle){.width = 200,       .height = 64 ,			   .y = 100,  .x = 300  }, .damagable = false, },
		(block){.texture = tile,    .size = (Rectangle){.width = 200,       .height = 64 ,             .y = -100, .x = 900  }, .damagable = false, },
		(block){.texture = tile,    .size = (Rectangle){.width = 200,       .height = 64 ,             .y = -300, .x = 1200 }, .damagable = false, },
		(block){.texture = deadly,  .size = (Rectangle){.width = 100000000, .height = 240 ,            .y = 1000, .x = -1200}, .damagable = true, },
		(block){.texture = deadly2, .size = (Rectangle){.width = 1200,      .height = 128,			   .y = -150, .x = 1400 }, .damagable = true, },
		(block){.texture = deadly2, .size = (Rectangle){.width = 1200,		.height = 128,			   .y = -550, .x = 1400 }, .damagable = true, },
		(block){.texture = deadly2, .size = (Rectangle){.width = 1200,		.height = 128,			   .y = -950, .x = 1400 }, .damagable = true, },
		(block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,			   .y = -220, .x = 1500 }, .damagable = false, },
		(block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -220, .x = 1900 }, .damagable = false, },
		(block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -220, .x = 2300 }, .damagable = false, },
		(block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -400, .x = 2600 }, .damagable = false, },
		(block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -600, .x = 2300 }, .damagable = false, },
		(block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -600, .x = 1900 }, .damagable = false, },
		(block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -600, .x = 1500 }, .damagable = false, },
		(block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -600, .x = 1500 }, .damagable = false },
		(block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -600, .x = 500 }, .damagable = false },
		(block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -800, .x = 0 }, .damagable = false },
		(block){.texture = deadly2, .size = (Rectangle){.width = 700,		.height = 64,			   .y = -500, .x = 400 }, .damagable = true, },
		(block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -1000, .x = 500 }, .damagable = false },
		(block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -1200, .x = 1000 }, .damagable = false },
		(block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -1200, .x = 1560 }, .damagable = false },
		(block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -1200, .x = 2120 }, .damagable = false },
		(block){.texture = deadly2, .size = (Rectangle){.width = 1000,		.height = 128,			   .y = -1450, .x = 1000 }, .damagable = true, },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -1380, .x = 2300 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -1500, .x = 2800 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -1600, .x = 3300 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -1700, .x = 3700 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -1900, .x = 3900 }, .damagable = false },
		(block){.texture = deadly2, .size = (Rectangle){.width = 1000,		.height = 128,			   .y = -2150, .x = 4000 }, .damagable = true, },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -1900, .x = 4400 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -1900, .x = 4900 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -2100, .x = 5300 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -2300, .x = 4900 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -2500, .x = 5300 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -2500, .x = 4900 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -2500, .x = 4900 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -2700, .x = 4900 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -2700, .x = 4500 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -2700, .x = 4100 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -2700, .x = 3700 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -2700, .x = 3200 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -2700, .x = 2800 }, .damagable = false },
		(block){.texture = deadly2, .size = (Rectangle){.width = -1000,		.height = 128,			   .y = -3000, .x = 2600 }, .damagable = true, },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -2700, .x = 2200 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -2700, .x = 1800 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -2900, .x = 1500 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -3100, .x = 1100 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -3300, .x = 900 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -3500, .x = 600 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -3600, .x = 300 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -3800, .x = 600 }, .damagable = false },
	    (block){.texture = tile,    .size = (Rectangle){.width = 200,		.height = 64 ,             .y = -3900, .x = 300 }, .damagable = false },
	};
	int blocks_count = sizeof(blocks) / sizeof(blocks[0]);
	player->hitbox.x = player->pos.x;
	player->hitbox.y = player->pos.y;
	int colided_count = 0;
	
	// player physics
	if (player->gravity >= 0) {
		for (int i = 0; i < blocks_count; i++) {
			if (CheckCollisionRecs(player->hitbox, (Rectangle){.x = blocks[i].size.x - 50, .y = blocks[i].size.y - blocks[i].texture.height - 10, .height = blocks[i].size.height, .width = blocks[i].size.width})) {
			    if (blocks[i].damagable) {
					gameover(player);
					break;
				}
				if (player->pos.y <= blocks[i].size.y - blocks[i].texture.height - 0) {
					player->is_grounded = true;
					if (player->state == STATE_JUMP_LEFT) {
						player->state = STATE_IDLE_LEFT;
					} else if (player->state == STATE_JUMP_RIGHT) { 
						player->state = STATE_IDLE_RIGHT;
					}
					player->gravity = 0.0f;
					player->pos.y = blocks[i].size.y - blocks[i].texture.height - 40;
					colided_count++;
				} else {
					if (player->pos.x <= blocks[i].size.x - 50) {
						player->pos.x -= player->speed;
					} else {
						player->pos.x += player->speed;
					}
					if (player->pos.y == blocks[i].size.y + blocks[i].size.height) {
						player->pos.y -= player->gravity;
					}
				}
			}
		}
	}
	
	// falling logics
	if (colided_count <= 0) {
		player->is_grounded = false;
		if (player->gravity < 10.0f) {
			player->gravity += 0.25f;
		}
	}
	
	if (player->pos.y <= -4000.0f) {
		state.current_scene = SCENE_ENDING;
		return;
	}


// applying gravity effect
	entity_gravitate(player);

	// rendering
	BeginDrawing();
		ClearBackground((Color){102, 64, 64, 0});
		#ifdef DEBUG
			char pos[100];
			sprintf(pos, "x: %f, y: %f", player->pos.x, player->pos.y);
			DrawText(pos ,0, 0, 10.0f, WHITE);
		#endif
		BeginMode2D(*cam);
			DrawTextEx(font, "Use A/D keys for movement and Space for jumping", (Vector2){.x = 500, .y = 100}, 15.0f, 1.0f, WHITE);
			DrawTextEx(font, "Hold shift and press space to make weak jump", (Vector2){.x = 1500, .y = -300}, 15.0f, 1.0f, WHITE);
			DrawTextEx(font, "Hold Z to speed up, when you are speed up you can not jump and gravity is stronger but you are faster", (Vector2){.x = 1500, .y = -800}, 15.0f, 1.0f, WHITE);
			draw_entity(player);
			for (int i = 0; i < blocks_count; i++) {
				draw_block(blocks[i]);
			}
		EndMode2D();
	EndDrawing(); 
}

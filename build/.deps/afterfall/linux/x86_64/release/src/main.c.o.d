{
    values = {
        "/usr/bin/gcc",
        {
            "-m64",
            "-fvisibility=hidden",
            "-O2",
            "-std=c23",
            "-Iinclude",
            "-isystem",
            "/home/justtechno/.xmake/packages/r/raygui/5.0/3fe9db1f5b064054af778ea7ff494d0f/include",
            "-isystem",
            "/home/justtechno/.xmake/packages/r/raylib/5.5/efaf75c5cc7042868d9f9fc4196a080a/include",
            "-Wall",
            "-Wextra",
            "-DNDEBUG"
        }
    },
    files = {
        "src/main.c"
    },
    depfiles_format = "gcc",
    depfiles = "main.o: src/main.c include/screens/welcome.h include/helper.h  include/screens/menus.h include/screens/credits.h  include/screens/game_over.h include/game/game_main.h  include/screens/beginning_cutscene.h  src/../assets/sprites/png/scenes/begining/begining_1.png  src/../assets/sprites/png/scenes/begining/begining_2.png  src/../assets/sprites/png/scenes/begining/begining_3.png  src/../assets/sprites/png/scenes/begining/begining_4.png  src/../assets/sprites/png/scenes/ending/ending_1.png  src/../assets/sprites/png/scenes/ending/ending_2.png  src/../assets/sprites/png/scenes/ending/ending_3.png  src/../assets/sprites/png/scenes/ending/ending_4.png  src/../assets/sprites/png/menu/greeting/logo.png  src/../assets/sprites/png/game/lava.png  src/../assets/sprites/png/game/spikes.png  src/../assets/sprites/png/menu/gameover/bg.png  src/../assets/sprites/png/menu/greeting/bg.png  src/../assets/sprites/png/game/tile.png  src/../assets/sprites/png/menu/gameover/title.png  src/../assets/fonts/third-party/pix-cyrillic/PixCyrillic.ttf  src/../assets/sprites/png/player/player_idle_1.png  src/../assets/sprites/png/player/player_idle_2.png  src/../assets/sprites/png/player/player_idle_3.png  src/../assets/sprites/png/player/player_idle_4.png  src/../assets/sprites/png/player/player_idle_5.png  src/../assets/sprites/png/player/player_walk_1.png  src/../assets/sprites/png/player/player_walk_2.png  src/../assets/sprites/png/player/player_walk_3.png  src/../assets/sprites/png/player/player_walk_4.png  src/../assets/sprites/png/player/player_walk_5.png  src/../assets/sprites/png/player/player_jump_1.png  src/../assets/sprites/png/player/player_jump_2.png  src/../assets/sprites/png/player/player_jump_3.png  src/../assets/sprites/png/player/player_jump_4.png  src/../assets/sprites/png/player/player_jump_5.png\
"
}
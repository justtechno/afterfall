{
    depfiles = "game_punch.o: src/game/game_punch.c include/game/game_punch.h  include/helper.h include/game/game_main.h\
",
    files = {
        "src/game/game_punch.c"
    },
    depfiles_format = "gcc",
    values = {
        "/usr/bin/gcc",
        {
            "-m64",
            "-g",
            "-O0",
            "-std=c23",
            "-Iinclude",
            "-DDEBUG",
            "-isystem",
            "/home/justtechno/.xmake/packages/r/raygui/5.0/3fe9db1f5b064054af778ea7ff494d0f/include",
            "-isystem",
            "/home/justtechno/.xmake/packages/r/raylib/5.5/efaf75c5cc7042868d9f9fc4196a080a/include",
            "-Wall",
            "-Wextra"
        }
    }
}
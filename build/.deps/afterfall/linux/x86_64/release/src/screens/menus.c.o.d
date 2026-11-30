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
        "src/screens/menus.c"
    },
    depfiles_format = "gcc",
    depfiles = "menus.o: src/screens/menus.c include/helper.h include/screens/menus.h  include/screens/beginning_cutscene.h\
"
}
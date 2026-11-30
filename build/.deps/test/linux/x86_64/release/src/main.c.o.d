{
    files = {
        "src/main.c"
    },
    depfiles = "main.o: src/main.c include/screens/welcome.h include/helper.h  include/screens/menus.h src/../assets/sprites/png/menu/greeting/logo.png  src/../assets/sprites/png/menu/greeting/bg.png  src/../assets/sprites/png/menu/button.png  src/../assets/sprites/png/menu/button_hover.png  src/../assets/fonts/third-party/pix-cyrillic/PixCyrillic.ttf\
",
    depfiles_format = "gcc",
    values = {
        "/usr/bin/gcc",
        {
            "-m64",
            "-fvisibility=hidden",
            "-O3",
            "-std=c23",
            "-Iinclude",
            "-isystem",
            "/home/justtechno/.xmake/packages/r/raygui/5.0/3fe9db1f5b064054af778ea7ff494d0f/include",
            "-isystem",
            "/home/justtechno/.xmake/packages/r/raylib/5.5/efaf75c5cc7042868d9f9fc4196a080a/include",
            "-DNDEBUG"
        }
    }
}
{
    depfiles_format = "gcc",
    values = {
        "/usr/bin/gcc",
        {
            "-m64",
            "-fvisibility=hidden",
            "-O3",
            "-std=c23",
            "-Iinclude",
            "-DNDEBUG"
        }
    },
    depfiles = "mainmenu.o: src/screens/mainmenu.c include/helper.h  include/immediate_gui.h\
",
    files = {
        "src/screens/mainmenu.c"
    }
}
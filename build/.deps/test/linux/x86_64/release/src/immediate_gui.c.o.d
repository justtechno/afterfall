{
    files = {
        "src/immediate_gui.c"
    },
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
    depfiles_format = "gcc",
    depfiles = "immediate_gui.o: src/immediate_gui.c include/immediate_gui.h\
"
}
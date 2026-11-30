set_project("afterfall")
add_rules("mode.debug", "mode.release", "plugin.compile_commands.autoupdate")
add_requires("raylib", "raygui")

target("afterfall")
    set_kind("binary")
    add_files("src/*.c")
	add_includedirs("include")
    add_files("src/screens/*.c")
    add_files("src/game/*.c")
	add_cflags("-Wall", "-Wextra")
    add_packages("raylib", "raygui")
    set_languages("c23")
	if is_mode("debug") then
		add_defines("DEBUG")
	end
	if is_mode("release") then
		set_optimize("faster")
	end

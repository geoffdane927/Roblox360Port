cmake_minimum_required(VERSION 3.25)
project(default CXX)

add_executable(default
    main.cpp
    GameCatalog.cpp
    GameBrowser.cpp
    ControllerInput.cpp
    PlaceRuntime.cpp
    SplitScreenLayout.cpp
)

set_target_properties(default PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS ON
)

target_include_directories(default PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_options(default PRIVATE -Wall -Wextra -Werror -fno-exceptions)

# xsdk turns the ELF title into default.xex for an RGH/JTAG Xbox 360.
xsdk_add_xex(default TITLE_ID 0x52425837 NAME "Roblox 2007 Xbox 360" VERSION 0.1.0.0)

# The console layout is default.xex beside Games/, not Games/ inside the source tree.
add_custom_command(TARGET default POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/Games"
        "$<TARGET_FILE_DIR:default>/Games"
    COMMENT "Copying the Games folder beside default.xex"
)

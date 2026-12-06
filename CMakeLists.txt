cmake_minimum_required(VERSION 3.10)
project(fak_app)

include_directories(${CMAKE_SOURCE_DIR})
include_directories(app)

add_subdirectory(lib)

find_package(SFML 2.5 REQUIRED system window graphics audio)

option(DEBUG "FAK_DBG define" OFF)
option(SANITIZE "Compile with memory sanitizers" OFF)
option(MINGW "Compile using MINGW gcc (AKA build Windows PE)" OFF)
option(OPTIMIZE "Apply maximum compile-time optimization" OFF)

set(CMAKE_CXX_STANDARD 17)

if(MINGW)
    SET(CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/cmake)
    SET(CMAKE_FIND_LIBRARY_SUFFIXES ".dll")

    include_directories(/usr/share/mingw-w64/include/)
    include_directories(/home/ferdinand/mingw/include/)

    add_compile_definitions(-DSFML_STATIC)
endif()

if(DEBUG)
    add_compile_definitions(-DFAK_DBG)
endif()

if(SANITIZE)
    add_compile_options(-fsanitize=address)
    add_link_options(-fsanitize=address)
endif ()

if(OPTIMIZE)
    add_compile_options(-O3)
endif ()

add_executable(fak_app
        io/evproc.hpp
        io/evproc.cpp
        io/kb.hpp
        io/ms.hpp
        io/ms.cpp
        io/window.hpp
        io/log.cpp
        io/log.hpp

        core/AppScene.hpp
        core/kernel.hpp
        core/kernel.cpp
        core/main-entry.cpp
        core/font.hpp

        dbg/bbind.hpp
        dbg/dbg.hpp
        dbg/dbg.cpp
        dbg/line.hpp
        dbg/text.hpp
        dbg/rect.hpp
        dbg/ctl.hpp
        dbg/circle.hpp

        bios/ini.hpp
        bios/rom.hpp

        utl/StrBuilder.hpp
        utl/strtools.hpp
        utl/strtools.cpp
        utl/Random.cpp
        utl/Random.hpp

        app/scenes/MainScene.cpp
        app/scenes/MainScene.hpp
        app/bios.cpp

        skt/Camera.cpp
        skt/Camera.hpp
        skt/TextureStorage.cpp
        skt/TextureStorage.hpp
        skt/SoundBlaster.cpp
        skt/SoundBlaster.hpp
)

if(MINGW)
    set(SFML_BIN_PATH "/home/ferdinand/mingw/SFML/lib")
    target_link_libraries(fak_app
            "${SFML_BIN_PATH}/libsfml-system-d.a"
            "${SFML_BIN_PATH}/libsfml-window-d.a"
            "${SFML_BIN_PATH}/libsfml-graphics-d.a"
            "${SFML_BIN_PATH}/libsfml-network-d.a"
            "${SFML_BIN_PATH}/libsfml-audio-d.a"
            "${SFML_BIN_PATH}/libopenal32.a"
            "${SFML_BIN_PATH}/libogg.a"
            "${SFML_BIN_PATH}/libfreetype.a"
            "${SFML_BIN_PATH}/libopenal32.a"
            "${SFML_BIN_PATH}/libFLAC.a"
            "${SFML_BIN_PATH}/libvorbisenc.a"
            "${SFML_BIN_PATH}/libvorbisfile.a"
            "${SFML_BIN_PATH}/libvorbis.a"
            opengl32
            ws2_32
            winmm
            gdi32
            user32
            kernel32

            jzon
    )
else()
    target_link_libraries(fak_app
            sfml-system sfml-window sfml-graphics sfml-audio
            jzon
    )
endif()
//
// Created by metatropeas on 12/14/25.
//

#include "bios/ini.hpp"
#include "io/log.hpp"
#include "core/kernel.hpp"
#include "scenes/MainScene.hpp"

void bios::boot(int argc, char **argv) {
    if (argc == 2 && std::string(argv[1]) == "--panic") {
        fakpanic("Test panic");
    }
    initial_scene = &app::main_scene;
}
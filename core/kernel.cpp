//
// Created by metatropeas on 7/14/25.
//

#include "kernel.hpp"

#include <fstream>

#include "lib/Jzon/Jzon.h"

#include "bios/ini.hpp"
#include "bios/rom.hpp"
#include "dbg/dbg.hpp"
#include "io/evproc.hpp"
#include "io/log.hpp"
#include "io/window.hpp"
#include "utl/StrBuilder.hpp"

#include "AppScene.hpp"
#include "fs.hpp"

#include "font.hpp"
#include "skt/SoundBlaster.hpp"
#include "skt/TextureStorage.hpp"

namespace core {

void gui_panic(const std::string& message, const std::string& title, const sf::Color& bgColor) {
    sf::Text text;
    text.setFont(font);
    //text.setCharacterSize(16);

    std::string totalStr = title + ": " + message;
    totalStr += "\n\n";
    totalStr += "\nPress ESC to Quit";

    float charSize = text.getCharacterSize() / 2.0f;
    float x = 0;
    for (int i = 0; i < totalStr.size(); i++) {
        if (totalStr[i] == '\n') {
            x = 0;
        }
        else {
            x += charSize;
        }

        if (x + charSize >= io::window.getSize().x) {
            x = 0;
            i++;
        }
    }
    text.setString(sf::String::fromUtf8(totalStr.begin(), totalStr.end()));
    text.setFillColor(sf::Color::White);

    io::window.setView(io::window.getDefaultView());

    while (io::window.isOpen()) {
        sf::Event sfev;
        while (io::window.pollEvent(sfev)) {
            if (sfev.type == sf::Event::Closed)
                io::window.close();
            else if (sfev.type == sf::Event::KeyPressed) {
                if (sfev.key.code == sf::Keyboard::Escape)
                    io::window.close();
            }
        }

        io::window.clear(bgColor);
        io::window.draw(text);
        io::window.display();
    }

    std::exit(1);
}

void init() {
    if (!stdfs::exists("fak-ini.json")) {
        kernel::panic("fak-ini.json file not found");
    }
    Jzon::Parser parser;
    auto json = parser.parseFile("fak-ini.json");
    if (parser.getError().empty() == false) {
        kernel::panic("Failed to parse core fak-ini.json file: " + parser.getError());
    }

    fs::data_dir_path = json.get("data-dir").toString();

    if (!std::filesystem::exists(fs::data_dir_path)) {
        kernel::panic("data-dir path (" + fs::data_dir_path.string() + ") does not exist");
    }
    if (!std::filesystem::is_directory(fs::data_dir_path)) {
        kernel::panic("data-dir path (" + fs::data_dir_path.string() + ") is not a directory");
    }

    io::window.create(bios::window_video_mode, bios::window_title, bios::window_style);
    io::window.setFramerateLimit(bios::window_fps);

    io::evproc::init();

    const auto fontPath = DATAPATH("core/PxPlus_IBM_EGA_8x14.ttf");
    if (!font.loadFromFile(fontPath.string()))
        kernel::panic("Core font at \"" + fontPath.string() + "\" is missing!");

#ifdef FAK_DBG
    dbg::sys::init();
#endif

    io::log::info("Kernel initialized successfully");

    io::log::info("Initializing SKT modules...");

    std::string line = "SoundBlaster: ";
    if constexpr (bios::no_sounds) {
        line += "Disabled";
    }
    else {
        line += "Enabled";
        skt::SoundBlaster::preload();
    }
    io::log::info(line);

    line = "TxrStorage: ";
    if constexpr (bios::no_textures) {
        line += "Disabled";
    }
    else {
        line += "Enabled";
        skt::txr_storage.preload();
    }
    io::log::info(line);

    io::log::info("Done");

    current_app_scene = bios::initial_scene;

    current_app_scene->init();

    io::log::info("App scene initialized");
}

void update() {
    io::window.deltaTime = io::window.deltaClock.restart();
    if (bios::window_constant_dt)
        io::window.deltaSecs = 0.2f;
    else
        io::window.deltaSecs = io::window.deltaTime.asSeconds() * bios::window_dt_k;

    if (current_app_scene->update()) {
        current_app_scene = current_app_scene->deinit();
        if (!current_app_scene) {
            io::window.close();
            return;
        }
        current_app_scene->init();
    }
    else {
        auto prevView = io::window.getView();
        io::window.setView(io::window.getDefaultView());
        dbg::sys::cast();
        dbg::sys::clear();
        io::window.setView(prevView);
    }
}

void kernel::startup(int argc, char** argv) {
    io::log::init();
    io::log::info("Log system initialized");
    io::log::info(sbf "Initializing FAK kernel v" + bios::major_kernel_ver + '.' + bios::minor_kernel_ver);

#ifndef FAK_DBG
    try {
#endif
        bios::boot(argc, argv);

        init();

        while (io::window.isOpen()) {
            io::evproc::update();

            io::window.clear(bios::bg_color);
            update();
            io::window.display();
        }
#ifndef FAK_DBG
    } catch (std::exception& e) {
        panic(sbf "Unhandled exception: " + e.what());
    }
#endif
}


void kernel::panic() {
    io::log::styled_ln("KERNEL PANIC", "\033[41m");
#ifdef FAK_STACKTRACE_ENABLED
    io::log::ln(stacktrace_to_string());
#endif
    std::abort();
}

void kernel::panic(const std::string &message) {
    io::log::error(message);
    if (dbg::sys::initialized) {
        gui_panic(message, "KERNEL PANIC", sf::Color::Blue);
    }
    panic();
}

void kernel::exit(int code) {
    io::log::ln(sbf_("Exit triggered with code ") + code);
    std::exit(code);
}
} // core
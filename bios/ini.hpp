//
// Created by metatropeas on 12/14/25.
//

#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/System/String.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/WindowStyle.hpp>

namespace core {
    class AppScene;
}

// Initial Kernel <-> Application communication
namespace bios {
    void boot(int argc, char** argv);

    inline sf::Color bg_color = sf::Color::Black;
    inline sf::VideoMode window_video_mode = sf::VideoMode(1280, 720);
    inline int window_fps = 60;
    inline int window_style = sf::Style::Default;
    inline std::string window_title = "FAK Test";
    inline core::AppScene* initial_scene = nullptr;
    inline float window_dt_k = 1.0f;
    inline bool window_constant_dt = false;
}
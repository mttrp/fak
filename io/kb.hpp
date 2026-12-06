//
// Created by metatropeas on 7/16/25.
//

#pragma once

#include <SFML/Window/Keyboard.hpp>

namespace io::kb {
    inline bool pressed[sf::Keyboard::KeyCount];
    inline sf::Uint32 input_char = 0;
}
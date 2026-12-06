//
// Created by metatropeas on 7/14/25.
//

#pragma once
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Mouse.hpp>



namespace io::ms {
    inline float frameWheelScroll = 0.0f;
    inline sf::Vector2f frameMovement;

    inline bool scrolledUp = false;
    inline bool scrolledDown = false;

    inline bool pressed[sf::Mouse::ButtonCount];

    // 'global' position
    inline sf::Vector2f pos;
    // 'local' position
    inline sf::Vector2f locPos;
}

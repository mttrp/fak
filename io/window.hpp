//
// Created by metatropeas on 7/14/25.
//

#pragma once

#include <SFML/Graphics.hpp>

namespace io {

class Window : public sf::RenderWindow {
public:

    sf::Clock clock;
    sf::Clock deltaClock;
    sf::Time deltaTime;
    float deltaSecs = 0.0f;
};

inline Window window;
    
} // io

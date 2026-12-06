//
// Created by metatropeas on 7/14/25.
//

#include "evproc.hpp"

#include "kb.hpp"
#include "ms.hpp"
#include "window.hpp"

namespace {

sf::Vector2i screenCenter;

void process_event(const sf::Event& sfev) {
    switch (sfev.type) {
        default:
            break;
        case sf::Event::Closed:
            io::window.close();
            break;
        case sf::Event::MouseWheelScrolled:
            if (!io::window.hasFocus()) break;

            io::ms::frameWheelScroll = sfev.mouseWheelScroll.delta;
            if(sfev.mouseWheelScroll.delta > 0.0f)
                io::ms::scrolledUp = true;
            else
                io::ms::scrolledDown = true;
            break;
        case sf::Event::MouseButtonPressed:
            if (!io::window.hasFocus()) break;

            io::ms::pressed[sfev.mouseButton.button] = true;
            break;
        case sf::Event::KeyPressed:
            if (!io::window.hasFocus()) break;

            io::kb::pressed[sfev.key.code] = true;
            break;
        case sf::Event::TextEntered:
            if (!io::window.hasFocus()) break;

            io::kb::input_char = sfev.text.unicode;
            break;
        case sf::Event::MouseMoved:
            if (!io::window.hasFocus()) break;

            io::ms::frameMovement = sf::Vector2f(sfev.mouseMove.x - screenCenter.x, sfev.mouseMove.y - screenCenter.y);
            break;
    }
}

}

void io::evproc::init() {

    screenCenter = sf::Vector2i(window.getSize()) / 2;
}

void io::evproc::update() {
    ms::frameWheelScroll = 0.0f;
    ms::frameMovement = {};
    ms::scrolledUp = ms::scrolledDown = false;

    kb::input_char = 0;

    for (bool& i : ms::pressed) {
        i = false;
    }

    for (bool& i : kb::pressed) {
        i = false;
    }

    auto pos = sf::Mouse::getPosition(window);
    ms::locPos = (sf::Vector2f)pos;
    ms::pos = window.mapPixelToCoords(pos);

    sf::Event sfev;
    while (window.pollEvent(sfev)) {
        process_event(sfev);
    }

    if (window.hasFocus() && keep_mouse_centered) {
        sf::Mouse::setPosition(screenCenter, window);
    }
}

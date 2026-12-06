//
// Created by metatropeas on 9/5/25.
//

// Breakpoint binds for keyboard/mouse input.

#pragma once
#include <csignal>

#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>

#define FAK_DBGBP() raise(SIGTRAP)

namespace dbg {
#ifdef FAK_DBG
    inline void bbKbHit(const sf::Keyboard::Key key)
    { if (sf::Keyboard::isKeyPressed(key)) FAK_DBGBP(); };
    inline void bbMsHit(const sf::Mouse::Button btn)
    { if (sf::Mouse::isButtonPressed(btn)) FAK_DBGBP(); };
#else
    #include "dbg/ctl.hpp"
    // DISABLED: non-debug build type
    #define bbKbHit(key) null_fnc()
    // DISABLED: non-debug build type
    #define bbMsHit(btn) null_fnc()
#endif
}

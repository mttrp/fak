//
// Created by metatropeas on 10/3/26.
//

#pragma once
#include <vector>
#include <SFML/System/Vector2.hpp>

namespace dbg {
    namespace sys {
        struct CircleHandler {
            sf::Vector2f pos;
            float radius;

            CircleHandler(const sf::Vector2f& pos, float radius)
                : pos(pos), radius(radius) {}
        };
        inline std::vector<CircleHandler> circle_handlers;
    }

#ifdef FAK_DBG
inline void circle(const sf::Vector2f& pos, float radius = 24.0f)
{ sys::circle_handlers.emplace_back(pos, radius); }
#else
#include "dbg/ctl.hpp"
// DISABLED: non-debug build type
#define line(...) null_fnc()
// DISABLED: non-debug build type
#define sector(...) null_fnc()
#endif
}

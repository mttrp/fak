//
// Created by metatropeas on 9/5/25.
//

#pragma once
#include <vector>
#include <SFML/System/Vector2.hpp>

namespace dbg {
    namespace sys {
        struct LineHandler {
            sf::Vector2f pos;
            float angle, len, width;

            LineHandler(const sf::Vector2f& pos, float ang, float len, float width)
                : pos(pos), angle(ang), len(len), width(width) {}
        };
        inline std::vector<LineHandler> line_handlers;
    }

#ifdef FAK_DBG
    inline void line(const sf::Vector2f& pos, float angle, float len, float width = 10.0f)
    { sys::line_handlers.emplace_back(pos, angle, len, width); }
    inline void sector(const sf::Vector2f& pos, float angle, float len, float sector)
    { line(pos, angle - sector, len);   line(pos, angle + sector, len); };
#else
    #include "dbg/ctl.hpp"
    // DISABLED: non-debug build type
    #define line(...) null_fnc()
    // DISABLED: non-debug build type
    #define sector(...) null_fnc()
#endif
}

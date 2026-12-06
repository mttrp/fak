//
// Created by metatropeas on 3/7/26.
//

#pragma once
#include <vector>
#include <SFML/System/Vector2.hpp>

namespace dbg {
    namespace sys {
        struct RectHandler {
            sf::Vector2f pos, size;

            RectHandler(const sf::Vector2f& pos, const sf::Vector2f& size)
                : pos(pos), size(size) {}
        };
        inline std::vector<RectHandler> rect_handlers;
    }

#ifdef FAK_DBG
    inline void rect(const sf::Vector2f& pos, const sf::Vector2f& size)
    { sys::rect_handlers.emplace_back(pos, size); }
#else
#include "dbg/ctl.hpp"
    // DISABLED: non-debug build type
#define rect(...) null_fnc()
#endif
}

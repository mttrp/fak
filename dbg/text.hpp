//
// Created by metatropeas on 9/6/25.
//

#pragma once

#include <string>
#include <vector>

namespace dbg {
    enum TextTransposition {
        TT_LeftTop = 0,
        TT_RightTop,
        TT_LeftBottom,
        TT_RightBottom,
    };

    namespace sys {
        struct TextHandler {
            TextTransposition tpos;
            std::string data;
            float size;

            TextHandler(TextTransposition tpos, const std::string& data, float size)
                : tpos(tpos), data(data), size(size) {}
        };

        struct PointTextHandler {
            sf::Vector2f pos;
            std::string data;
            float size;


            PointTextHandler(const sf::Vector2f& pos, const std::string& data, float size)
                : pos(pos), data(data), size(size) {}
        };

        inline std::vector<TextHandler> text_handlers;
        inline std::vector<PointTextHandler> point_text_handlers;

    }

#ifdef FAK_DBG
    inline void ctext(const std::string& str, TextTransposition tpos, float size = 24.0f)
    { sys::text_handlers.emplace_back(tpos, str, size); };

    inline void ptext(const std::string& str, const sf::Vector2f& pos, float size = 24.0f)
    { sys::point_text_handlers.emplace_back(pos, str, size); };
#else
    #include "dbg/ctl.hpp"
    // DISABLED: non-debug build type
    #define ctext(...) null_fnc()
    // DISABLED: non-debug build type
    #define ptext(...) null_fnc()
#endif
}

//
// Created by metatropeas on 9/5/25.
//

#include "dbg.hpp"

#include "circle.hpp"
#include "io/window.hpp"
#include "utl/strtools.hpp"

#include "line.hpp"
#include "rect.hpp"
#include "text.hpp"
#include "core/font.hpp"

namespace {
    auto dbgColor = sf::Color(100, 200, 100);

    sf::RectangleShape dbgLineRender;
    sf::Text dbgTextRender;
    sf::CircleShape dbgCircleRender;

    float dbgCorners[4];

    sf::Vector2f dbgTextSizeUnit;
}

void dbg::sys::init() {
    dbgLineRender.setFillColor(dbgColor);
    dbgTextRender.setFillColor(dbgColor);
    dbgCircleRender.setFillColor(dbgColor);
    dbgTextRender.setFont(core::font);

    dbgTextSizeUnit.x = core::font.getGlyph('_', 128, false).advance;
    dbgTextSizeUnit.y = core::font.getLineSpacing(128);


    dbgTextSizeUnit /= 124.0f;

    initialized = true;
}

void dbg::sys::cast() {

    for (float& corner : dbgCorners) {
        corner = 0.0f;
    }

    for (const auto& handler : line_handlers) {
        dbgLineRender.setPosition(handler.pos);
        dbgLineRender.setSize({handler.width, handler.len});
        dbgLineRender.setOrigin({handler.width / 2.0f, 0});
        dbgLineRender.setRotation(handler.angle);

        io::window.draw(dbgLineRender);
    }

    sf::Vector2f bounds;
    for (const auto& handler : text_handlers) {
        auto& corner = dbgCorners[handler.tpos];
        dbgTextRender.setString(handler.data);
        dbgTextRender.setCharacterSize(handler.size);

        switch (handler.tpos) {
            case TT_LeftBottom:
                bounds = utl::find_text_bounds(handler.data, handler.size, dbgTextSizeUnit);
                dbgTextRender.setPosition(0.0f, io::window.getSize().y - (corner + bounds.y));
                break;
            case TT_RightTop:
                bounds = utl::find_text_bounds(handler.data, handler.size, dbgTextSizeUnit);
                dbgTextRender.setPosition(io::window.getSize().x - bounds.x, corner);
                break;
            case TT_LeftTop:
                dbgTextRender.setPosition(0.0f, corner);
                break;
            case TT_RightBottom:
                bounds = utl::find_text_bounds(handler.data, handler.size, dbgTextSizeUnit);
                dbgTextRender.setPosition(io::window.getSize().x- bounds.x, io::window.getSize().y - (corner + bounds.y));
                break;
        }


        corner += handler.size * 1.1f;

        io::window.draw(dbgTextRender);
    }

    for (const auto& handler : point_text_handlers) {
        dbgTextRender.setPosition(handler.pos);
        dbgTextRender.setString(handler.data);
        dbgTextRender.setCharacterSize(handler.size);

        io::window.draw(dbgTextRender);
    }

    dbgLineRender.setOrigin(0, 0);
    dbgLineRender.setRotation(0);

    for (const auto& handler : rect_handlers) {
        dbgLineRender.setPosition(handler.pos);
        dbgLineRender.setSize(handler.size);

        io::window.draw(dbgLineRender);
    }

    for (const auto& handler : circle_handlers) {
        dbgCircleRender.setPosition(handler.pos);
        dbgCircleRender.setRadius(handler.radius);
        dbgCircleRender.setOrigin(handler.radius, handler.radius);

        io::window.draw(dbgCircleRender);
    }
}

void dbg::sys::clear() {
    line_handlers.clear();
    text_handlers.clear();
    point_text_handlers.clear();
    rect_handlers.clear();
}

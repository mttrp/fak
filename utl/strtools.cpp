//
// Created by metatropeas on 12/14/25.
//
#include "strtools.hpp"

#include <SFML/Graphics/Color.hpp>

namespace utl {

sf::Vector2f find_text_bounds(std::string_view text, float scale, sf::Vector2f unit) {
    sf::Vector2f bounds;
    sf::Vector2f offset;

    for (char c : text) {
        switch (c) {
            default:
                offset.x += scale * unit.x;
                break;
            case '\n':
                offset.x = 0;
                offset.y += scale * unit.y;
                break;
            case '\t':
                offset.x += scale * unit.x * 3;
                break;
        }
        if (offset.x > bounds.x)
            bounds.x = offset.x;
        if (offset.y > bounds.y)
            bounds.y = offset.y;
    }

    if (text.front() != '\n')
        bounds.y += scale * unit.y;

    return bounds;
}

std::string str_format_size(size_t bytes, int precision) {
    constexpr const char* units[] = {"B", "KB", "MB", "GB", "TB", "PB", "EB"};
    int unitIndex = 0;
    auto sz = static_cast<double>(bytes);
    while (sz >= 1024 && unitIndex < std::size(units) - 1) {
        sz /= 1024;
        unitIndex++;
    }
    std::string res = std::to_string(sz);
    size_t dot = res.find('.');
    if (dot != std::string::npos) {
        if (dot + 1 + precision < res.size())
            res.erase(dot + 1 + precision);
    }
    return res + units[unitIndex];
}

sf::Color hex_to_color(std::string_view hex) {
    sf::Color color = sf::Color::Black;
    if (hex.size() == 7) { // #RRGGBB
        color.r = hex_c(hex[1]) << 4 | hex_c(hex[2]);
        color.g = hex_c(hex[3]) << 4 | hex_c(hex[4]);
        color.b = hex_c(hex[5]) << 4 | hex_c(hex[6]);
    }
    else if (hex.size() == 10 && hex[7] == '_') { // #RRGGBB_AA
        color.r = hex_c(hex[1]) << 4 | hex_c(hex[2]);
        color.g = hex_c(hex[3]) << 4 | hex_c(hex[4]);
        color.b = hex_c(hex[5]) << 4 | hex_c(hex[6]);
        color.a = hex_c(hex[8]) << 4 | hex_c(hex[9]);
    }
    else if (hex.size() == 4) { // #RGB
        color.r = hex_c(hex[1]) << 4 | hex_c(hex[1]);
        color.g = hex_c(hex[2]) << 4 | hex_c(hex[2]);
        color.b = hex_c(hex[3]) << 4 | hex_c(hex[3]);
    }
    else if (hex.size() == 6 && hex[4] == '_') { // #RGB_A
        color.r = hex_c(hex[1]) << 4 | hex_c(hex[1]);
        color.g = hex_c(hex[2]) << 4 | hex_c(hex[2]);
        color.b = hex_c(hex[3]) << 4 | hex_c(hex[3]);
        color.a = hex_c(hex[5]) << 4 | hex_c(hex[5]);
    }
    return color;
}

} // utl
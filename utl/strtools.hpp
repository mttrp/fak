//
// Created by metatropeas on 12/14/25.
//

#pragma once
#include <string>
#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/System/Vector3.hpp>

namespace utl {

/// \param text: input text (only \n and \t control chars are supported)
/// \param scale: multiplier of unit
/// \param unit: size of a single letter
sf::Vector2f find_text_bounds(std::string_view text, float scale, sf::Vector2f unit);

/// \param bytes: number to format as string
/// \param precision: number of decimal places
std::string str_format_size(size_t bytes, int precision = 1);

template<typename T>
std::string str_vector2(const sf::Vector2<T>& vec) {
    return std::to_string(vec.x) + "," + std::to_string(vec.y);
}

template<typename T>
std::string str_vector3(const sf::Vector3<T>& vec) {
    return std::to_string(vec.x) + "," + std::to_string(vec.y) + ", " + std::to_string(vec.z);
}

inline int hex_c(const char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'a' && c <= 'f') {
        return c - 'a' + 10;
    }
    if (c >= 'A' && c <= 'F') {
        return c - 'A' + 10;
    }
    return -1;
}

sf::Color hex_to_color(std::string_view hex);

}

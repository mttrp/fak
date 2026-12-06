#pragma once

#include <SFML/Graphics.hpp>
#include <cmath>

#define LERPDEF(start, end, t) (start * (1 - t) + end * t)

template<typename T>
inline sf::Vector2<T> operator*(const sf::Vector2<T>& v1, const sf::Vector2<T>& v2)
{ return sf::Vector2<T>(v1.x * v2.x, v1.y * v2.y); }
template<typename T>
inline sf::Vector2<T> operator/(const sf::Vector2<T>& v1, const sf::Vector2<T>& v2)
{ return sf::Vector2<T>(v1.x / v2.x, v1.y / v2.y); }

template<typename T>
inline void operator /= (sf::Vector2<T>& v1, const sf::Vector2<T>& v2) { v1.x /= v2.x; v1.y /= v2.y; }
template<typename T>
inline void operator *= (sf::Vector2<T>& v1, const sf::Vector2<T>& v2) { v1.x *= v2.x; v1.y *= v2.y; }

namespace sfm
{
    static constexpr float PI = 3.14159265359f;
    static constexpr float R2D_KX = 180.0f / PI;
    static constexpr float D2R_KX = PI / 180.0f;

    // Float-based color structure.
    struct fColor {
        float
            r = 0,
            g = 0,
            b = 0,
            a = 0;

        fColor() = default;
        explicit fColor(const sf::Color& color) {
            r = color.r;
            g = color.g;
            b = color.b;
            a = color.a;
        }
        [[nodiscard]] sf::Color convert() const {
            sf::Color color;
            color.r = r;
            color.g = g;
            color.b = b;
            color.a = a;
            return color;
        }

        fColor& operator * (float v) {
            r = std::clamp(0.0f, 255.0f, r * v);
            g = std::clamp(0.0f, 255.0f, g * v);
            b = std::clamp(0.0f, 255.0f, b * v);
            return *this;
        }
        fColor& operator / (float v) {
            r = std::clamp(0.0f, 255.0f, r / v);
            g = std::clamp(0.0f, 255.0f, g / v);
            b = std::clamp(0.0f, 255.0f, b / v);
            return *this;
        }
        fColor& operator + (const fColor& other) {
            r = std::clamp(0.0f, 255.0f, r + other.r);
            g = std::clamp(0.0f, 255.0f, g + other.g);
            b = std::clamp(0.0f, 255.0f, b + other.b);
            return *this;
        }
        fColor& operator - (const fColor& other) {
            r = std::clamp(0.0f, 255.0f, r - other.r);
            g = std::clamp(0.0f, 255.0f, g - other.g);
            b = std::clamp(0.0f, 255.0f, b - other.b);
            return *this;
        }
        fColor& operator * (const fColor& other) {
            r = std::clamp(0.0f, 255.0f, r * other.r);
            g = std::clamp(0.0f, 255.0f, g * other.g);
            b = std::clamp(0.0f, 255.0f, b * other.b);
            return *this;
        }
        fColor& operator / (const fColor& other) {
            r = std::clamp(0.0f, 255.0f, r / other.r);
            g = std::clamp(0.0f, 255.0f, g / other.g);
            b = std::clamp(0.0f, 255.0f, b / other.b);
            return *this;
        }
        fColor& operator *= (float v) {
            *this = *this * v;
            return *this;
        }
        fColor& operator /= (float v) {
            *this = *this / v;
            return *this;
        }
        fColor& operator += (const fColor& other) {
            *this = *this + other;
            return *this;
        }
        fColor& operator -= (const fColor& other) {
            *this = *this - other;
            return *this;
        }
    };

    // Apply [alpha] to [color] without blending.
    inline sf::Color apply(const sf::Color& color, unsigned char alpha) {
        return {color.r, color.g, color.b, alpha};
    }

    inline float rad2Deg(float rad)
    {
        return rad * R2D_KX;
    }

    inline float deg2Rad(float deg)
    {
        return deg * D2R_KX;
    }

    inline float ivectorsAngle(const sf::Vector2i& vecFrom, const sf::Vector2i& vecTo) {
        return rad2Deg(atan2(vecTo.y - vecFrom.y, vecTo.x - vecFrom.x));
    }

    inline float vectorsAngle(const sf::Vector2f& vecFrom, const sf::Vector2f& vecTo)
    {
        return rad2Deg(atan2f(vecTo.y - vecFrom.y, vecTo.x - vecFrom.x));
    }

    inline float vectorsAngle(const sf::Vector2f& vec)
    {
        return rad2Deg(atan2f(vec.y, vec.x));
    }

    inline int ivectorsDistance(const sf::Vector2i& vecFrom, const sf::Vector2i& vecTo) {
        return sqrt((vecTo.x - vecFrom.x) * (vecTo.x - vecFrom.y) +  (vecTo.y - vecFrom.y) * (vecTo.y - vecFrom.y));
    }

    inline float vectorsDistance(const sf::Vector2f& vecFrom, const sf::Vector2f& vecTo)
    {
        return sqrtf(powf(vecTo.x - vecFrom.x, 2) + powf(vecTo.y - vecFrom.y, 2));
    }

    inline sf::Vector2f normalizeVector(const sf::Vector2f& vec)
    {
        float length = sqrtf(powf(vec.x, 2) + powf(vec.y, 2));
        return {vec.x / length, vec.y / length};
    }

    inline sf::Vector2f rotateVector(const sf::Vector2f& vec, float angle)
    {
        float radAngle = deg2Rad(angle);
        return {vec.x * cosf(radAngle) - vec.y * sinf(radAngle),
                vec.x * sinf(radAngle) + vec.y * cosf(radAngle)};
    }

    inline sf::Vector2f rotateVector(const sf::Vector2f& vec, float angle, const sf::Vector2f& origin)
    {
        sf::Vector2f newVec = vec - origin;
        return rotateVector(newVec, angle) + origin;
    }

    inline sf::Vector2f moveVector(const sf::Vector2f& vec, float angle, float distance)
    {
        float radAng = deg2Rad(angle);
        return {
            vec.x + cosf(radAng) * distance,
            vec.y + sinf(radAng) * distance
        };
    }

    inline sf::Vector2f makeVector(float angle, float length) {
        float radAng = deg2Rad(angle);
        return {cosf(radAng) * length, sinf(radAng) * length};
    }
    inline float vectorLength(const sf::Vector2f& vec) {
        return sqrtf(powf(vec.x, 2) + powf(vec.y, 2));
    }
    inline float vectorRotation(const sf::Vector2f& vec) {
        return rad2Deg(atan2f(vec.y, vec.x));
    }

    inline bool rayIntersectsCircle(const sf::Vector2f& origin, float angle, const sf::Vector2f& target, float radius) {
        sf::Vector2f dir;
        float radAng = deg2Rad(angle);
        dir.x = cosf(radAng);
        dir.y = sinf(radAng);
        sf::Vector2f delta = target - origin;
        float t = delta.x * dir.x + delta.y * dir.y;

        float distSqOrigin = delta.x * delta.x + delta.y * delta.y;
        float radiusSq = radius * radius;
        // origin is inside circle
        if (distSqOrigin <= radiusSq)
            return true;
        // the circle is behind the ray
        if (t < 0)
            return false;

        float distSq = distSqOrigin - t * t;

        return distSq <= radiusSq;
    }
}
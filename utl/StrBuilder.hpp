//
// Created by metatropeas on 12/14/25.
//

#pragma once

#include <string>

namespace utl {

class StrBuilder {
    std::string data;
public:

    StrBuilder() = default;
    StrBuilder(const std::string& str)
        : data(str) {}
    StrBuilder(const char* str)
        : data(str) {}

    // different operator is to prevent collisions with other overloads
    StrBuilder operator / (const StrBuilder& other) const
    { return StrBuilder(data + other.data); }
    StrBuilder operator + (const std::string& str) const
    { return StrBuilder(data + str); }
    StrBuilder operator + (const char* str) const
    { return StrBuilder(data + str); }
    StrBuilder operator + (char c) const
    { return StrBuilder(data + c); }
    StrBuilder operator + (int integer) const
    { return StrBuilder(data + std::to_string(integer)); }
    StrBuilder operator + (size_t integer) const
    { return StrBuilder(data + std::to_string(integer)); }
    StrBuilder operator + (float floating) const
    { return StrBuilder(data + std::to_string(floating)); }
    StrBuilder operator + (double floating) const
    { return StrBuilder(data + std::to_string(floating)); }

    StrBuilder& operator /= (const StrBuilder& other) {
        data += other.data;
        return *this;
    }
    StrBuilder& operator += (const std::string& str) {
        data += str;
        return *this;
    }
    StrBuilder& operator += (const char* str) {
        data += str;
        return *this;
    }
    StrBuilder& operator += (char c) {
        data += c;
        return *this;
    }
    StrBuilder& operator += (int integer) {
        data += std::to_string(integer);
        return *this;
    }
    StrBuilder& operator += (size_t integer) {
        data += std::to_string(integer);
        return *this;
    }
    StrBuilder& operator += (float floating) {
        data += std::to_string(floating);
        return *this;
    }
    StrBuilder& operator += (double floating) {
        data += std::to_string(floating);
        return *this;
    }

    std::string get() const { return data; }
    operator std::string() const { return data; }
};

} // utl

#ifndef sbf
// Str Builder Format
// Prefix for string expressions to make them StrBuilder-based
#define sbf utl::StrBuilder{} +
#define sbf_(root) utl::StrBuilder{root}
#else
#error some define is already uses the 'sbf' define
#endif
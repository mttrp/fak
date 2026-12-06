//
// Created by metatropeas on 11/16/25.
//

#pragma once
#include <random>
#include <stdexcept>

namespace utl {

class Random {
    std::random_device rd;
    std::mt19937 gen;
public:
    Random()
    : gen(rd()) {}
    explicit Random(int seed)
    : gen(seed) {}

    int irandom(int min, int max);
    float frandom(float min, float max);
    template<typename T>
    T& random_of(std::vector<T>& vec) {
        if (vec.empty())
            throw std::runtime_error("core::Random::randomOf failed: empty input vector");
        return vec.at(irandom(0, vec.size() - 1));
    }
    template<typename T>
    const T& random_of(const std::vector<T>& vec) {
        if (vec.empty())
            throw std::runtime_error("core::Random::randomOf failed: empty input vector");
        return vec.at(irandom(0, vec.size() - 1));
    }
};

inline Random random;
inline int irand(int min, int max)
{ return random.irandom(min, max); }
inline float frand(float min, float max)
{ return random.frandom(min, max); }
template<typename T>
inline T& random_of(std::vector<T>& vec)
{ return random.random_of(vec); }
template<typename T>
inline const T& randomOf(const std::vector<T>& vec)
{ return random.random_of(vec); }


} // core

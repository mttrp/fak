//
// Created by metatropeas on 11/16/25.
//

#include "Random.hpp"

namespace utl {
    int Random::irandom(int min, int max) {
        std::uniform_int_distribution distrib(min, max);
        return distrib(gen);
    }

    float Random::frandom(float min, float max) {
        std::uniform_real_distribution<float> distrib(min, max);
        return distrib(gen);
    }
} // core
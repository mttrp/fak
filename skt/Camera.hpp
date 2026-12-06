//
// Created by metatropeas on 7/24/26.
//

#pragma once
#include <SFML/Graphics/View.hpp>

namespace skt {

class Camera {
    sf::View view;

    sf::Vector2f mouseAnchor;
    sf::FloatRect bounds;

public:
    float scale = 1.0f;

    float zoomTracking = 0.1f;
    float centerTracking = 0.1f;

    float targetScale = 1.0f;
    sf::Vector2f targetCenter;

    bool controlEnabled = false;

    void zoom(float amount);

    void init();
    void update();

    static void setToLocal();
    void setToGlobal() const;
    void setCenter(const sf::Vector2f &center);
    sf::Vector2f getCenter() const;

    sf::FloatRect getGlobalBounds() const;
};

inline Camera camera;

} // skt

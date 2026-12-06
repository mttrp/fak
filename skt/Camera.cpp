//
// Created by metatropeas on 7/24/26.
//

#include "Camera.hpp"

#include "io/log.hpp"
#include "io/ms.hpp"
#include "io/window.hpp"
#include "lib/sfmath.hpp"

namespace skt {
void Camera::zoom(float amount) {
    targetScale *= amount;
}

void Camera::init() {
    view = io::window.getDefaultView();
    targetCenter = view.getCenter();
    targetScale = 1.0f;
    scale = 1.0f;

    auto size = view.getSize();
    bounds = {targetCenter.x - size.x / 2.0f, targetCenter.y - size.y / 2.0f, size.x, size.y};
}

void Camera::update() {
    bool cameraChanged = false;

    if (controlEnabled) {
        if (sf::Mouse::isButtonPressed(sf::Mouse::Middle)) {
            if (io::ms::pressed[sf::Mouse::Middle]) {
                mouseAnchor = io::ms::pos;
            }
            else {
                auto delta = io::ms::pos - mouseAnchor;
                targetCenter -= delta;
                mouseAnchor = io::ms::pos;
            }
        }
    }

    if (scale != targetScale) {
        float nextScale;
        if (std::abs(scale / targetScale) < 0.1f)
            nextScale = targetScale;
        else
            nextScale = LERPDEF(scale, targetScale, zoomTracking);
        float delta = nextScale / scale;
        view.zoom(delta);
        scale = nextScale;
        cameraChanged = true;
    }

    auto center = view.getCenter();
    if (targetCenter != center) {
        sf::Vector2f nextCenter;
        if (std::abs(targetCenter.x - center.x) < 0.01f && std::abs(targetCenter.y - center.y) < 0.01f)
            nextCenter = targetCenter;
        else
            nextCenter = LERPDEF(center, targetCenter, centerTracking);
        view.setCenter(nextCenter);
        center = nextCenter;
        cameraChanged = true;
    }

    if (!cameraChanged)
        return;

    auto size = view.getSize();
    bounds = {center.x - size.x / 2.0f, center.y - size.y / 2.0f, size.x, size.y};

    io::window.setView(view);
}

void Camera::setToLocal() {
    io::window.setView(io::window.getDefaultView());
}

void Camera::setToGlobal() const {
    io::window.setView(view);
}

void Camera::setCenter(const sf::Vector2f &center) {
    targetCenter = center;
    view.setCenter(center);
    io::window.setView(view);
    bounds.left = center.x - bounds.width / 2.0f;
    bounds.top = center.y - bounds.height / 2.0f;
}

sf::Vector2f Camera::getCenter() const {
    return view.getCenter();
}

sf::FloatRect Camera::getGlobalBounds() const {
    return bounds;
}
} // skt
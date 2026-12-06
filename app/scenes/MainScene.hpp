//
// Created by metatropeas on 11/5/25.
//

#pragma once

#include "core/AppScene.hpp"

namespace app {

class MainScene : public core::AppScene {
    void init() override;
    bool update() override;
    AppScene* deinit() override;
};

inline MainScene main_scene;

} // app

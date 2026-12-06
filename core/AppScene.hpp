//
// Created by metatropeas on 7/14/25.
//

#pragma once

namespace core {

class AppScene {
public:
    virtual ~AppScene() = default;

    virtual void init() = 0;
    virtual bool update() = 0;
    virtual AppScene* deinit() = 0;
};

inline AppScene* current_app_scene = nullptr;

} // core

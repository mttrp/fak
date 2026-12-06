//
// Created by metatropeas on 7/14/25.
//

#pragma once
#include <functional>
#include <set>
#include <SFML/Window/Event.hpp>

namespace sf { class Event; }

namespace io::evproc {

inline bool keep_mouse_centered = false;

void init();
void update();

}


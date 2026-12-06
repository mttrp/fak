//
// Created by metatropeas on 9/5/25.
//

#pragma once

namespace dbg::sys {
    void init();
    void cast();
    void clear();

inline bool initialized = false;
}
namespace dbg {
inline bool entitiesView = false;
inline bool logsView = false;
}
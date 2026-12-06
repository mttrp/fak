//
// Created by ferdinand on 8/13/26.
//

#pragma once
#include <string_view>

// A declaration-only header file for ff, so that you don't have to include the large
// main file in your header.

namespace ff {
    class Exception;
    class File;

    void readFullFile(const std::string& filename, std::string& output);
    void writeFullFile(const std::string &filename, std::string_view input);
}
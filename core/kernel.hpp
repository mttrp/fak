//
// Created by metatropeas on 7/14/25.
//

#pragma once
#include <filesystem>

#define fakpanic(msg) core::kernel::panic(std::string(__PRETTY_FUNCTION__) + ": " + msg)

namespace core::kernel {
    void startup(int argc, char** argv);
    [[noreturn]] void panic();
    [[noreturn]] void panic(const std::string& message);
    [[noreturn]] void exit(int code);
}

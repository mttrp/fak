//
// Created by metatropeas on 12/13/25.
//

#pragma once
#include <string>

namespace io::log {
    enum PreferredOutput {
        File,
        Console,
    } inline preferred = Console;

    inline std::string local_logs;

    void init();

    void error(const std::string& message);
    void warn(const std::string& message);
    void info(const std::string& message);

    // log without any prefix like in info/others
    void ln(const std::string& string);
    void styled_ln(const std::string& string, const std::string& style);
};

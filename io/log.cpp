//
// Created by metatropeas on 12/13/25.
//

#include "log.hpp"

#include <fstream>
#include <iostream>

#include "core/kernel.hpp"

namespace {

std::ofstream output_file;

std::ostream* out_stream = nullptr;
bool colors_enabled = false;

int log_lines = 0;
int max_log_lines = 15;

bool init_file() {
    output_file.open("fak_app.log");
    if (output_file.is_open()) {
        out_stream = &output_file;
        return true;
    }
    return false;
}

void init_console() {
    out_stream = &std::cout;
#ifdef WIN32
    colors_enabled = false;
#else
    colors_enabled = true;
#endif
}

}

void io::log::init() {
    switch (preferred) {
        case File:
            if (!init_file())
                goto console_fallback;
            break;
        case Console:
        console_fallback:
            init_console();
            break;
    }
    if (!out_stream)
        core::kernel::panic();
}

void io::log::error(const std::string &message) {
    if (colors_enabled) {
        *out_stream << "\033[31m";
        *out_stream << "ERROR: " << message << '\n';
        *out_stream << "\033[0m";
    }
    else {
        *out_stream << "ERROR: " << message << '\n';
    }
    local_logs += "ERROR:";
    local_logs += message;
    local_logs += '\n';
    if (++log_lines == max_log_lines) {
        log_lines--;
        local_logs.erase(0, local_logs.find('\n') + 1);
    }
}

void io::log::warn(const std::string &message) {
    if (colors_enabled) {
        *out_stream << "\033[33m";
        *out_stream << "WARN: " << message << '\n';
        *out_stream << "\033[0m";
    }
    else {
        *out_stream << "WARN: " << message << '\n';
    }
    local_logs += "WARN:";
    local_logs += message;
    local_logs += '\n';
    if (++log_lines == max_log_lines) {
        log_lines--;
        local_logs.erase(0, local_logs.find('\n') + 1);
    }
}

void io::log::info(const std::string &message) {
    if (colors_enabled) {
        *out_stream << "\033[34m";
        *out_stream << "INFO: " << message << '\n';
        *out_stream << "\033[0m";
    }
    else {
        *out_stream << "INFO: " << message << '\n';
    }
    local_logs += "INFO:";
    local_logs += message;
    local_logs += '\n';
    if (++log_lines == max_log_lines) {
        log_lines--;
        local_logs.erase(0, local_logs.find('\n') + 1);
    }
}

void io::log::ln(const std::string &string) {
    *out_stream << string << '\n';
}

void io::log::styled_ln(const std::string &string, const std::string &style) {
    if (colors_enabled) {
        *out_stream << style;
        *out_stream << string;
        *out_stream << "\033[0m\n";
    }
    else {
        *out_stream << string << '\n';
    }
}
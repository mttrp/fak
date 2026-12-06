//
// Created by metatropeas on 3/25/26.
//

#pragma once
#include "lib/ff/ff.h"

#include <filesystem>

namespace stdfs = std::filesystem;

#define DATAPATH(arg) (core::fs::data_dir_path / (arg))

namespace core::fs {
    inline stdfs::path data_dir_path;
}

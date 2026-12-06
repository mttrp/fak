//
// Created by metatropeas on 5/1/26.
//

#include "TextureStorage.hpp"

#include "core/fs.hpp"
#include "core/kernel.hpp"
#include "lib/Jzon/Jzon.h"

namespace skt {
bool TextureStorage::load(const std::string &name) {
    auto& txr = textures[name];
    auto* ptr = new sf::Texture();
    txr = ptr;
    return ptr->loadFromFile(DATAPATH("txr/" + name).string());
}

void TextureStorage::iterateFolder(const std::string &folder, std::vector<std::string> &output) const {
    std::string prefix = DATAPATH("txr/").string();
    stdfs::path folderPath = prefix;
    folderPath /= folder;
    for (const auto& entry : stdfs::directory_iterator(folderPath)) {
        if (!entry.is_regular_file())
            continue;
        auto path = entry.path();
        auto filename = path.filename();
        if (filename.string()[0] == '.')
            continue;
        if (!allowedExtensions.count(filename.extension().string()))
            continue;
        output.emplace_back(path.string().erase(0, prefix.length()));
    }
}

void TextureStorage::searchTextures(std::vector<std::string> &output) {
    Jzon::Parser parser;
    Jzon::Node rules = parser.parseFile(DATAPATH("txr/targets.json").string());

    if (parser.getError().empty() == false)
        core::kernel::panic("Cannot parse txr/targets.json file: " + parser.getError());

    Jzon::Node foldersArray = rules.get("folders");
    Jzon::Node extensionsArray = rules.get("extensions");

    for (int i = 0; i < extensionsArray.getCount(); i++) {
        allowedExtensions.emplace(extensionsArray.get(i).toString());
    }

    for (int i = 0; i < foldersArray.getCount(); i++) {
        iterateFolder(foldersArray.get(i).toString(), output);
    }
}

sf::Texture & TextureStorage::get(const std::string &name) {
    auto iter = textures.find(name);
    if (iter == textures.end()) {
        core::kernel::panic("Cannot access texture \"" + name + "\"");
    }
    return *textures.at(name);
}

sf::Texture * TextureStorage::get_optional(const std::string &name) {
    auto iter = textures.find(name);
    if (iter == textures.end()) {
        return nullptr;
    }
    return textures.at(name);
}

void TextureStorage::free() {
    for (const auto& pair : textures) {
        delete pair.second;
    }
    textures.clear();
}

void TextureStorage::preload() {
    std::vector<std::string> targets;
    searchTextures(targets);

    for (const auto& target : targets) {
        if (!load(target)) {
            core::kernel::panic("Cannot preload texture \"" + target + "\"");
        }
    }
}
} // skt
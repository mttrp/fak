//
// Created by metatropeas on 5/1/26.
//

#pragma once
#include <map>
#include <set>
#include <SFML/Graphics/Texture.hpp>


namespace skt {

class TextureStorage {
    std::map<std::string, sf::Texture*> textures;

    std::set<std::string> allowedExtensions;

    bool load(const std::string& name);

    void iterateFolder(const std::string& folder, std::vector<std::string>& output) const;
    void searchTextures(std::vector<std::string>& output);
public:
    sf::Texture& get(const std::string& name);
    sf::Texture* get_optional(const std::string& name);
    void free();

    void preload();
};

inline TextureStorage txr_storage;

} // skt

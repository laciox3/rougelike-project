#pragma once

#include <SFML/Graphics.hpp>
#include <unordered_map>
#include <string>

class AssetManager {
private:
    std::unordered_map<std::string, sf::Texture> textures_;

public:
    void loadTexture(const std::string& id, const std::string& filepath);
    const sf::Texture& getTexture(const std::string& id) const;
    bool hasTexture(const std::string& id) const;
};
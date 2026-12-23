#include "core/AssetManager.hpp"

#include <stdexcept>

void AssetManager::loadTexture(const std::string& id, const std::string& filepath) {
    sf::Texture tex;

    if (!tex.loadFromFile(filepath)) {
        throw std::runtime_error("Failed to load texture '" + id + "' from: " + filepath);
    }

    tex.setSmooth(false);
    textures_[id] = std::move(tex);
}

const sf::Texture& AssetManager::getTexture(const std::string& id) const {
    auto it = textures_.find(id);
    if (it == textures_.end()) throw std::runtime_error("Texture not found: " + id);

    return it->second;
}

bool AssetManager::hasTexture(const std::string& id) const {
    return textures_.contains(id);
}
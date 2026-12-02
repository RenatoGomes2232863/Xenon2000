#include "engine/ResourceManager.h"
#include <filesystem>
#include <stdexcept>
#include <utility>

namespace engine {

    std::string ResourceManager::normalizePath(
        const std::string& filePath
    ) {
        return std::filesystem::path(filePath)
            .lexically_normal()
            .generic_string();
    }

    Texture& ResourceManager::loadTexture(
        Renderer& renderer,
        const std::string& filePath
    ) {
        const std::string path = normalizePath(filePath);

        auto it = m_textures.find(path);

        if (it != m_textures.end()) {
            return *it->second;
        }

        std::unique_ptr<Texture> texture =
            renderer.createTexture(path);

        if (!texture) {
            throw std::runtime_error(
                "Failed to load texture: " + path
            );
        }

        auto result = m_textures.emplace(
            path,
            std::move(texture)
        );

        return *result.first->second;
    }

    Texture& ResourceManager::getTexture(
        const std::string& filePath
    ) {
        const std::string path = normalizePath(filePath);

        auto it = m_textures.find(path);

        if (it == m_textures.end()) {
            throw std::runtime_error(
                "Texture not found in ResourceManager: " + path
            );
        }

        return *it->second;
    }

    bool ResourceManager::hasTexture(
        const std::string& filePath
    ) const {
        const std::string path = normalizePath(filePath);

        return m_textures.find(path) != m_textures.end();
    }

    void ResourceManager::clear() noexcept {
        m_textures.clear();
    }

}
#pragma once

#include "engine/Renderer.h"
#include "engine/Texture.h"
#include <memory>
#include <string>
#include <unordered_map>

namespace engine {

    class ResourceManager {
    public:
        Texture& loadTexture(
            Renderer& renderer,
            const std::string& filePath
        );

        Texture& getTexture(
            const std::string& filePath
        );

        bool hasTexture(
            const std::string& filePath
        ) const;

        void clear() noexcept;

    private:
        static std::string normalizePath(
            const std::string& filePath
        );

        std::unordered_map<
            std::string,
            std::unique_ptr<Texture>
        > m_textures;
    };

}
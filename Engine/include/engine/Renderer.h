#pragma once

#include <glm/vec2.hpp>
#include <glm/vec4.hpp>
#include <memory>
#include <string>

namespace engine {

    class Texture;

    class Renderer {
    public:
        virtual ~Renderer() = default;

        virtual void drawRectangle(
            const glm::vec2& position,
            const glm::vec2& size,
            const glm::vec4& color,
            float rotation = 0.0f
        ) = 0;

        virtual void drawTexture(
            const Texture& texture,
            const glm::vec2& position,
            const glm::vec2& size,
            float rotation = 0.0f
        ) = 0;

        virtual void drawTextureRegion(
            const Texture& texture,
            const glm::vec2& position,
            const glm::vec2& size,
            const glm::vec2& uvPosition,
            const glm::vec2& uvSize,
            float rotation = 0.0f
        ) = 0;

        virtual glm::vec2 getViewportSize() const = 0;

        virtual std::unique_ptr<Texture> createTexture(
            const std::string& filePath
        ) = 0;
    };

}

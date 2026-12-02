#pragma once

#include "engine/Renderer.h"
#include <memory>

namespace engine {

    class OpenGLRenderer : public Renderer {
    public:
        OpenGLRenderer();
        ~OpenGLRenderer() override;

        glm::vec2 getViewportSize() const override;

        std::unique_ptr<Texture> createTexture(
            const std::string& filePath
        ) override;

        OpenGLRenderer(const OpenGLRenderer&) = delete;
        OpenGLRenderer& operator=(const OpenGLRenderer&) = delete;

        void drawRectangle(
            const glm::vec2& position,
            const glm::vec2& size,
            const glm::vec4& color
        ) override;
        
        void drawTexture(
            const Texture& texture,
            const glm::vec2& position,
            const glm::vec2& size
        ) override;

        void drawTextureRegion(
            const Texture& texture,
            const glm::vec2& position,
            const glm::vec2& size,
            const glm::vec2& uvPosition,
            const glm::vec2& uvSize
        ) override;

    private:
        class Impl;
        std::unique_ptr<Impl> m_impl;
    };

}

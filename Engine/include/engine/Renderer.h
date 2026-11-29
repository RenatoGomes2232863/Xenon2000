#pragma once

#include <memory>
#include <glm/vec2.hpp>
#include <glm/vec4.hpp>

namespace engine {

    class Renderer {
    public:
        Renderer();
        ~Renderer();

        Renderer(const Renderer&) = delete;
        Renderer& operator=(const Renderer&) = delete;

        void drawRectangle(
            const glm::vec2& position,
            const glm::vec2& size,
            const glm::vec4& color
        );

    private:
        class Impl;
        std::unique_ptr<Impl> m_impl;
    };

}

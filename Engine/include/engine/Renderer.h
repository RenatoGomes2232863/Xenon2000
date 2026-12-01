#pragma once

#include <glm/vec2.hpp>
#include <glm/vec4.hpp>

namespace engine {

    class Renderer {
    public:
        virtual ~Renderer() = default;

        virtual void drawRectangle(
            const glm::vec2& position,
            const glm::vec2& size,
            const glm::vec4& color
        ) = 0;
    };

}

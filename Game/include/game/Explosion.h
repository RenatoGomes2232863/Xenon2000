#pragma once

#include <engine/Renderer.h>
#include <engine/Texture.h>
#include <glm/vec2.hpp>

namespace game {

    class Explosion {
    public:
        explicit Explosion(const glm::vec2& position);

        bool update(float deltaTime);

        void render(
            engine::Renderer& renderer,
            const engine::Texture& texture
        ) const;

    private:
        glm::vec2 m_position;
        glm::vec2 m_size{ 64.0f, 64.0f };

        int m_animationFrame = 0;
        float m_animationTimer = 0.0f;

        static constexpr int FRAME_COLUMNS = 5;
        static constexpr int FRAME_ROWS = 2;
        static constexpr int TOTAL_FRAMES = 10;

        static constexpr float FRAME_DURATION = 0.06f;
    };

}
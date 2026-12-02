#include "game/Explosion.h"

namespace game {

    Explosion::Explosion(const glm::vec2& position)
        : m_position(position) {
    }

    bool Explosion::update(float deltaTime) {

        m_animationTimer += deltaTime;

        if (m_animationTimer >= FRAME_DURATION) {
            m_animationTimer -= FRAME_DURATION;
            ++m_animationFrame;
        }

        return m_animationFrame < TOTAL_FRAMES;
    }

    void Explosion::render(
        engine::Renderer& renderer,
        const engine::Texture& texture
    ) const {

        const int column = m_animationFrame % FRAME_COLUMNS;
        const int row = m_animationFrame / FRAME_COLUMNS;

        const glm::vec2 uvPosition(
            static_cast<float>(column) / FRAME_COLUMNS,
            static_cast<float>(row) / FRAME_ROWS
        );

        const glm::vec2 uvSize(
            1.0f / FRAME_COLUMNS,
            1.0f / FRAME_ROWS
        );

        renderer.drawTextureRegion(
            texture,
            m_position,
            m_size,
            uvPosition,
            uvSize
        );
    }

}
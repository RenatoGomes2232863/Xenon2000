#include "game/Projectile.h"

namespace game {

    Projectile::Projectile(
        const glm::vec2& position,
        float speed
    )
        : m_position(position),
        m_speed(speed),
        m_size(16.0f, 32.0f) {
    }

    bool Projectile::update(float deltaTime) {
        m_position.y -= m_speed * deltaTime;

        return m_position.y + m_size.y >= 0.0f;
    }

    void Projectile::render(
        engine::Renderer& renderer,
        const engine::Texture& texture
    ) const {
        renderer.drawTexture(
            texture,
            m_position,
            m_size
        );
    }

    const glm::vec2& Projectile::getPosition() const noexcept {
        return m_position;
    }

    const glm::vec2& Projectile::getSize() const noexcept {
        return m_size;
    }
}
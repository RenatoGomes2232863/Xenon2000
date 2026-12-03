#include "game/EnemyProjectile.h"
#include <glm/geometric.hpp>
#include <cmath>

namespace game {

    EnemyProjectile::EnemyProjectile(
        const glm::vec2& position,
        const glm::vec2& target,
        float speed
    )
        : m_position(position) {

        glm::vec2 direction = target - position;

        const float distance = glm::length(direction);

        if (distance > 0.0f) {
            direction /= distance;
        }
        else {
            direction = glm::vec2(0.0f, 1.0f);
        }

        m_velocity = direction * speed;
    }

    bool EnemyProjectile::update(
        float deltaTime,
        const glm::vec2& viewportSize
    ) {

        m_position += m_velocity * deltaTime;

        m_animationTimer += deltaTime;

        while (m_animationTimer >= FRAME_DURATION) {
            m_animationTimer -= FRAME_DURATION;
            m_animationFrame =
                (m_animationFrame + 1) % FRAME_COUNT;
        }

        return m_position.x + m_size.x >= 0.0f &&
            m_position.x - m_size.x <= viewportSize.x &&
            m_position.y + m_size.y >= 0.0f &&
            m_position.y - m_size.y <= viewportSize.y;
    }

    void EnemyProjectile::render(
        engine::Renderer& renderer,
        const engine::Texture& texture
    ) const {

        const float frameWidth = 1.0f / FRAME_COUNT;

        const glm::vec2 uvPosition(
            m_animationFrame * frameWidth,
            0.0f
        );

        const glm::vec2 uvSize(
            frameWidth,
            1.0f
        );

        const float rotation = std::atan2(
            m_velocity.y,
            m_velocity.x
        );

        renderer.drawTextureRegion(
            texture,
            m_position,
            m_size,
            uvPosition,
            uvSize,
            rotation
        );
    }

    const glm::vec2& EnemyProjectile::getPosition() const noexcept {
        return m_position;
    }

    const glm::vec2& EnemyProjectile::getSize() const noexcept {
        return m_size;
    }

    void EnemyProjectile::createPhysicsBody(
        engine::PhysicsWorld& world
    ) {

        if (m_physicsBody != 0) {
            return;
        }

        m_physicsBody = world.createBox(
            m_position,
            m_size,
            engine::PhysicsBodyType::Dynamic,
            false
        );
    }

    void EnemyProjectile::syncPhysicsBody(
        engine::PhysicsWorld& world
    ) {

        if (m_physicsBody != 0) {
            world.setPosition(m_physicsBody, m_position);
        }
    }

    void EnemyProjectile::destroyPhysicsBody(
        engine::PhysicsWorld& world
    ) {

        if (m_physicsBody != 0) {
            world.destroyBody(m_physicsBody);
            m_physicsBody = 0;
        }
    }

    engine::PhysicsBodyHandle
        EnemyProjectile::getPhysicsBodyHandle() const noexcept {
        return m_physicsBody;
    }

}

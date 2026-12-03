#include "game/Enemy.h"

namespace game {

    Enemy::Enemy(const glm::vec2& position, float speed)
        : m_position(position),
        m_speed(speed) {
    }

    bool Enemy::update(float deltaTime, float viewportHeight) {

        m_position.y += m_speed * deltaTime;

        m_animationTimer += deltaTime;

        if (m_animationTimer >= FRAME_DURATION) {
            m_animationTimer -= FRAME_DURATION;

            m_animationFrame =
                (m_animationFrame + 1) %
                (FRAME_COLUMNS * FRAME_ROWS);
        }

        return m_position.y - m_size.y * 0.5f <= viewportHeight;
    }

    void Enemy::render(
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

    const glm::vec2& Enemy::getPosition() const noexcept {
        return m_position;
    }

    const glm::vec2& Enemy::getSize() const noexcept {
        return m_size;
    }

    void Enemy::createPhysicsBody(engine::PhysicsWorld& world) {
        if (m_physicsBody != 0) {
            return;
        }

        m_physicsBody = world.createBox(
            m_position,
            m_size,
            engine::PhysicsBodyType::Dynamic
        );
    }

    void Enemy::syncPhysicsBody(engine::PhysicsWorld& world) {
        if (m_physicsBody == 0) {
            return;
        }

        world.setPosition(m_physicsBody, m_position);
    }

    void Enemy::destroyPhysicsBody(engine::PhysicsWorld& world) {
        if (m_physicsBody == 0) {
            return;
        }

        world.destroyBody(m_physicsBody);
        m_physicsBody = 0;
    }

    engine::PhysicsBodyHandle Enemy::getPhysicsBodyHandle() const noexcept {
        return m_physicsBody;
    }
}
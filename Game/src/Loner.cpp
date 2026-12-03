#include "game/Loner.h"
#include <algorithm>

namespace game {

    Loner::Loner(const glm::vec2& position, float speed)
        : m_position(position),
        m_speed(speed) {
    }

    bool Loner::update(float deltaTime, float viewportWidth) {

        m_position.x += m_speed * m_direction * deltaTime;

        const float halfWidth = m_size.x * 0.5f;

        if (viewportWidth > 0.0f) {

            if (m_position.x < halfWidth) {
                m_position.x = halfWidth;
                m_direction = 1.0f;
            }
            else if (m_position.x > viewportWidth - halfWidth) {
                m_position.x = viewportWidth - halfWidth;
                m_direction = -1.0f;
            }
        }

        m_animationTimer += deltaTime;

        while (m_animationTimer >= FRAME_DURATION) {
            m_animationTimer -= FRAME_DURATION;
            m_animationFrame =
                (m_animationFrame + 1) % TOTAL_FRAMES;
        }

        return true;
    }

    void Loner::render(
        engine::Renderer& renderer,
        const engine::Texture& texture
    ) const {

        const float frameWidth = 1.0f / FRAME_COLUMNS;
        const float frameHeight = 1.0f / FRAME_ROWS;

        const int column = m_animationFrame % FRAME_COLUMNS;
        const int row = m_animationFrame / FRAME_COLUMNS;

        const glm::vec2 uvPosition(
            column * frameWidth,
            row * frameHeight
        );

        const glm::vec2 uvSize(
            frameWidth,
            frameHeight
        );

        renderer.drawTextureRegion(
            texture,
            m_position,
            m_size,
            uvPosition,
            uvSize
        );
    }

    const glm::vec2& Loner::getPosition() const noexcept {
        return m_position;
    }

    const glm::vec2& Loner::getSize() const noexcept {
        return m_size;
    }

    void Loner::createPhysicsBody(engine::PhysicsWorld& world) {

        if (m_physicsBody != 0) {
            return;
        }

        m_physicsBody = world.createBox(
            m_position,
            m_size,
            engine::PhysicsBodyType::Dynamic
        );
    }

    void Loner::syncPhysicsBody(engine::PhysicsWorld& world) {

        if (m_physicsBody != 0) {
            world.setPosition(m_physicsBody, m_position);
        }
    }

    void Loner::destroyPhysicsBody(engine::PhysicsWorld& world) {

        if (m_physicsBody != 0) {
            world.destroyBody(m_physicsBody);
            m_physicsBody = 0;
        }
    }

    engine::PhysicsBodyHandle
        Loner::getPhysicsBodyHandle() const noexcept {
        return m_physicsBody;
    }

}

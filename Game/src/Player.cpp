#include "game/Player.h"
#include <glm/geometric.hpp>
#include <algorithm>

namespace game {

    Player::Player()
        : m_position(640.0f, 360.0f),
        m_speed(300.0f) {
    }

    void Player::update(
        const engine::Input& input,
        float deltaTime,
        const glm::vec2& viewportSize
    ) {
        glm::vec2 direction(0.0f, 0.0f);

        if (input.isKeyDown(engine::Key::W))
            direction.y -= 1.0f;

        if (input.isKeyDown(engine::Key::S))
            direction.y += 1.0f;

        if (input.isKeyDown(engine::Key::A))
            direction.x -= 1.0f;

        if (input.isKeyDown(engine::Key::D))
            direction.x += 1.0f;

        if (glm::length(direction) > 0.0f) {
            direction = glm::normalize(direction);
        }

        m_position += direction * m_speed * deltaTime;

        const glm::vec2 halfSize(
            PLAYER_SIZE * 0.5f,
            PLAYER_SIZE * 0.5f
        );

        if (viewportSize.x > 0.0f && viewportSize.y > 0.0f) {
            m_position.x = std::clamp(
                m_position.x,
                halfSize.x,
                std::max(halfSize.x, viewportSize.x - halfSize.x)
            );

            m_position.y = std::clamp(
                m_position.y,
                halfSize.y,
                std::max(halfSize.y, viewportSize.y - halfSize.y)
            );
        }

        int firstFrame = 3;

        if (input.isKeyDown(engine::Key::A) &&
            !input.isKeyDown(engine::Key::D)) {
            firstFrame = 0;
        }
        else if (input.isKeyDown(engine::Key::D) &&
            !input.isKeyDown(engine::Key::A)) {
            firstFrame = 4;
        }

        if (firstFrame != m_animationFirstFrame) {
            m_animationFirstFrame = firstFrame;
            m_animationTimer = 0.0f;
            m_animationFrame = firstFrame;
        }

        if (firstFrame != 3 && m_animationFrame < firstFrame + 2) {
            m_animationTimer += deltaTime;

            if (m_animationTimer >= FRAME_DURATION) {
                m_animationTimer -= FRAME_DURATION;
                ++m_animationFrame;
            }
        }
    }

    const glm::vec2& Player::getPosition() const noexcept {
        return m_position;
    }

    int Player::getAnimationFrame() const noexcept {
        return m_animationFrame;
    }

    void Player::setPosition(const glm::vec2& position) {
        m_position = position;
    }
    
    void Player::takeDamage(int amount) {
        if (amount > 0) {
            m_health -= amount;

            if (m_health < 0) {
                m_health = 0;
            }
        }
    }

    int Player::getHealth() const noexcept {
        return m_health;
    }

    bool Player::isAlive() const noexcept {
        return m_health > 0;
    }

    void Player::createPhysicsBody(engine::PhysicsWorld& world) {
        if (m_physicsBody != 0) {
            return;
        }

        m_physicsBody = world.createBox(
            m_position,
            glm::vec2(PLAYER_SIZE, PLAYER_SIZE),
            engine::PhysicsBodyType::Kinematic,
            true
        );
    }

    void Player::syncPhysicsBody(engine::PhysicsWorld& world) {
        if (m_physicsBody == 0) {
            return;
        }

        world.setPosition(m_physicsBody, m_position);
    }

    void Player::resetPhysicsBody(engine::PhysicsWorld& world) {
        if (m_physicsBody != 0) {
            world.destroyBody(m_physicsBody);
            m_physicsBody = 0;
        }

        m_position = glm::vec2(640.0f, 360.0f);
        m_health = 3;

        m_animationTimer = 0.0f;
        m_animationFrame = 3;
        m_animationFirstFrame = 3;

        createPhysicsBody(world);
    }

    engine::PhysicsBodyHandle Player::getPhysicsBodyHandle() const noexcept {
        return m_physicsBody;
    }
}

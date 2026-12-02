#include "game/Player.h"
#include <glm/geometric.hpp>

namespace game {

    Player::Player()
        : m_position(640.0f, 360.0f),
        m_speed(300.0f) {
    }

    void Player::update(
        const engine::Input& input,
        float deltaTime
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

}

#include "game/Player.h"
#include <glm/geometric.hpp>

namespace game {

    Player::Player()
        : m_position(0.0f, 0.0f),
        m_speed(300.0f) {
    }

    void Player::update(const engine::Input& input, float deltaTime) {
        glm::vec2 direction(0.0f, 0.0f);

        if (input.isKeyDown(engine::Key::W)) {
            direction.y += 1.0f;
        }

        if (input.isKeyDown(engine::Key::S)) {
            direction.y -= 1.0f;
        }

        if (input.isKeyDown(engine::Key::A)) {
            direction.x -= 1.0f;
        }

        if (input.isKeyDown(engine::Key::D)) {
            direction.x += 1.0f;
        }

        if (glm::length(direction) > 0.0f) {
            direction = glm::normalize(direction);
        }

        m_position += direction * m_speed * deltaTime;
    }

    const glm::vec2& Player::getPosition() const noexcept {
        return m_position;
    }

}

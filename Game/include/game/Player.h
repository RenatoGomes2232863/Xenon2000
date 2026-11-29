#pragma once

#include <engine/Input.h>
#include <glm/vec2.hpp>

namespace game {

    class Player {
    public:
        Player();

        void update(const engine::Input& input, float deltaTime);

        const glm::vec2& getPosition() const noexcept;

    private:
        glm::vec2 m_position;
        float m_speed;
    };

}

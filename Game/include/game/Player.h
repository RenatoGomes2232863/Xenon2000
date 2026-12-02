#pragma once

#include <engine/Input.h>
#include <glm/vec2.hpp>

namespace game {

    class Player {
    public:
        Player();

        void update(
            const engine::Input& input,
            float deltaTime,
            const glm::vec2& viewportSize
        );

        const glm::vec2& getPosition() const noexcept;

        int getAnimationFrame() const noexcept;
        void setPosition(const glm::vec2& position);
        void takeDamage(int amount);
        int getHealth() const noexcept;
        bool isAlive() const noexcept;


    private:
        glm::vec2 m_position;
        float m_speed;

        float m_animationTimer = 0.0f;
        int m_animationFrame = 3;
        int m_animationFirstFrame = 3;
        int m_health = 3;

        static constexpr float FRAME_DURATION = 0.12f;
    };

}

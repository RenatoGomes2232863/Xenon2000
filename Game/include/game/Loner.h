#pragma once

#include <engine/Renderer.h>
#include <engine/Texture.h>
#include <engine/PhysicsWorld.h>
#include <glm/vec2.hpp>

namespace game {

    class Loner {
    public:
        Loner(const glm::vec2& position, float speed);

        bool update(float deltaTime, float viewportWidth);

        void render(
            engine::Renderer& renderer,
            const engine::Texture& texture
        ) const;

        const glm::vec2& getPosition() const noexcept;
        const glm::vec2& getSize() const noexcept;

        void createPhysicsBody(engine::PhysicsWorld& world);
        void syncPhysicsBody(engine::PhysicsWorld& world);
        void destroyPhysicsBody(engine::PhysicsWorld& world);

        engine::PhysicsBodyHandle getPhysicsBodyHandle() const noexcept;

    private:
        glm::vec2 m_position;
        glm::vec2 m_size{ 64.0f, 64.0f };

        float m_speed;

        int m_animationFrame = 0;
        float m_animationTimer = 0.0f;

        float m_direction = 1.0f;

        engine::PhysicsBodyHandle m_physicsBody = 0;

        static constexpr int FRAME_COLUMNS = 4;
        static constexpr int FRAME_ROWS = 4;
        static constexpr int TOTAL_FRAMES = 16;

        static constexpr float FRAME_DURATION = 0.10f;
    };

}

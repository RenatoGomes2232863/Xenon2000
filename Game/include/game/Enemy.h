#pragma once

#include <engine/Renderer.h>
#include <engine/Texture.h>
#include <glm/vec2.hpp>
#include <engine/PhysicsWorld.h>

namespace game {

    class Enemy {
    public:
        Enemy(const glm::vec2& position, float speed);

        bool update(float deltaTime, float viewportHeight);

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
        glm::vec2 m_size{ 64.0f, 32.0f };

        float m_speed;

        int m_animationFrame = 0;
        float m_animationTimer = 0.0f;

        static constexpr int FRAME_COLUMNS = 4;
        static constexpr int FRAME_ROWS = 6;
        static constexpr float FRAME_DURATION = 0.1f;

        engine::PhysicsBodyHandle m_physicsBody = 0;
    };

}
#pragma once

#include <engine/Renderer.h>
#include <engine/Texture.h>
#include <engine/PhysicsWorld.h>
#include <glm/vec2.hpp>

namespace game {

    class EnemyProjectile {
    public:
        EnemyProjectile(
            const glm::vec2& position,
            const glm::vec2& target,
            float speed
        );

        bool update(float deltaTime, const glm::vec2& viewportSize);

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
        glm::vec2 m_velocity;
        glm::vec2 m_size{ 16.0f, 16.0f };

        int m_animationFrame = 0;
        float m_animationTimer = 0.0f;

        engine::PhysicsBodyHandle m_physicsBody = 0;

        static constexpr int FRAME_COUNT = 8;
        static constexpr float FRAME_DURATION = 0.08f;
        
        float m_rotation = 0.0f;
    };

}

#pragma once

#include <engine/Renderer.h>
#include <engine/Texture.h>
#include <glm/vec2.hpp>
#include <engine/PhysicsWorld.h>

namespace game {

    class Projectile {
    public:
        Projectile(
            const glm::vec2& position,
            float speed
        );

        bool update(float deltaTime);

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
        float m_speed;
        glm::vec2 m_size;

        engine::PhysicsBodyHandle m_physicsBody = 0;
    };

}
#pragma once

#include <glm/vec2.hpp>
#include <cstdint>
#include <memory>
#include <vector>

namespace engine {

    enum class PhysicsBodyType {
        Static,
        Kinematic,
        Dynamic
    };

    using PhysicsBodyHandle = std::uint32_t;

    struct PhysicsContact {
        PhysicsBodyHandle bodyA;
        PhysicsBodyHandle bodyB;
    };

    class PhysicsWorld {
    public:
        PhysicsWorld();
        ~PhysicsWorld();

        PhysicsWorld(const PhysicsWorld&) = delete;
        PhysicsWorld& operator=(const PhysicsWorld&) = delete;

        PhysicsBodyHandle createBox(
            const glm::vec2& position,
            const glm::vec2& size,
            PhysicsBodyType type,
            bool isSensor = false
        );

        void destroyBody(PhysicsBodyHandle handle);

        void setPosition(
            PhysicsBodyHandle handle,
            const glm::vec2& position
        );

        glm::vec2 getPosition(PhysicsBodyHandle handle) const;

        void step(float deltaTime);

        const std::vector<PhysicsContact>& getContacts() const noexcept;

    private:
        class Impl;
        std::unique_ptr<Impl> m_impl;
    };

}

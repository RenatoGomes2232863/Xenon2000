#include "engine/PhysicsWorld.h"
#include <box2d/box2d.h>
#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <unordered_map>
#include <vector>

namespace engine {

    namespace {
        constexpr float PIXELS_PER_METER = 100.0f;
    }

    class PhysicsWorld::Impl {
    public:
        Impl() {
            b2WorldDef worldDef = b2DefaultWorldDef();
            worldDef.gravity = { 0.0f, 0.0f };

            worldId = b2CreateWorld(&worldDef);

            if (!b2World_IsValid(worldId)) {
                throw std::runtime_error(
                    "Failed to create Box2D world."
                );
            }
        }

        ~Impl() {
            if (b2World_IsValid(worldId)) {
                b2DestroyWorld(worldId);
            }
        }

        b2WorldId worldId = b2_nullWorldId;

        std::unordered_map<PhysicsBodyHandle, b2BodyId> bodies;
        PhysicsBodyHandle nextHandle = 1;

        std::vector<PhysicsContact> contacts;

        float accumulator = 0.0f;

        static constexpr float FIXED_TIME_STEP = 1.0f / 60.0f;
        static constexpr int SUB_STEPS = 4;
    };

    PhysicsWorld::PhysicsWorld()
        : m_impl(std::make_unique<Impl>()) {
    }

    PhysicsWorld::~PhysicsWorld() = default;

    PhysicsBodyHandle PhysicsWorld::createBox(
        const glm::vec2& position,
        const glm::vec2& size,
        PhysicsBodyType type,
        bool isSensor
    ) {

        if (size.x <= 0.0f || size.y <= 0.0f) {
            throw std::invalid_argument(
                "Physics box dimensions must be positive."
            );
        }

        b2BodyDef bodyDef = b2DefaultBodyDef();

        bodyDef.position = {
            position.x / PIXELS_PER_METER,
            position.y / PIXELS_PER_METER
        };

        switch (type) {
        case PhysicsBodyType::Static:
            bodyDef.type = b2_staticBody;
            break;

        case PhysicsBodyType::Kinematic:
            bodyDef.type = b2_kinematicBody;
            break;

        case PhysicsBodyType::Dynamic:
            bodyDef.type = b2_dynamicBody;
            break;
        }

        b2BodyId bodyId = b2CreateBody(
            m_impl->worldId,
            &bodyDef
        );

        b2ShapeDef shapeDef = b2DefaultShapeDef();

        if (type == PhysicsBodyType::Dynamic) {
            shapeDef.density = 1.0f;
        }

        shapeDef.isSensor = isSensor;
        shapeDef.enableSensorEvents = isSensor;
        shapeDef.enableContactEvents = !isSensor;

        shapeDef.isSensor = true;
        shapeDef.enableSensorEvents = true;

        b2Polygon box = b2MakeBox(
            size.x / (2.0f * PIXELS_PER_METER),
            size.y / (2.0f * PIXELS_PER_METER)
        );

        const PhysicsBodyHandle handle = m_impl->nextHandle++;

        b2ShapeId shapeId = b2CreatePolygonShape(
            bodyId,
            &shapeDef,
            &box
        );

        b2Shape_SetUserData(
            shapeId,
            reinterpret_cast<void*>(
                static_cast<std::uintptr_t>(handle)
                )
        );

        m_impl->bodies.emplace(handle, bodyId);

        return handle;
    }

    void PhysicsWorld::destroyBody(PhysicsBodyHandle handle) {
        const auto it = m_impl->bodies.find(handle);

        if (it == m_impl->bodies.end()) {
            return;
        }

        b2DestroyBody(it->second);
        m_impl->bodies.erase(it);
    }

    void PhysicsWorld::setPosition(
        PhysicsBodyHandle handle,
        const glm::vec2& position
    ) {
        const auto it = m_impl->bodies.find(handle);

        if (it == m_impl->bodies.end()) {
            return;
        }

        const b2Vec2 physicsPosition = {
            position.x / PIXELS_PER_METER,
            position.y / PIXELS_PER_METER
        };

        b2Body_SetTransform(
            it->second,
            physicsPosition,
            b2MakeRot(0.0f)
        );
    }

    glm::vec2 PhysicsWorld::getPosition(
        PhysicsBodyHandle handle
    ) const {
        const auto it = m_impl->bodies.find(handle);

        if (it == m_impl->bodies.end()) {
            return glm::vec2(0.0f);
        }

        const b2Vec2 position = b2Body_GetPosition(it->second);

        return glm::vec2(
            position.x * PIXELS_PER_METER,
            position.y * PIXELS_PER_METER
        );
    }

    void PhysicsWorld::step(float deltaTime) {
        m_impl->contacts.clear();

        if (deltaTime <= 0.0f) {
            return;
        }

        m_impl->accumulator += std::min(deltaTime, 0.25f);

        while (m_impl->accumulator >= Impl::FIXED_TIME_STEP) {
            b2World_Step(
                m_impl->worldId,
                Impl::FIXED_TIME_STEP,
                Impl::SUB_STEPS
            );

            const b2SensorEvents events =
                b2World_GetSensorEvents(m_impl->worldId);

            for (int i = 0; i < events.beginCount; ++i) {
                const b2SensorBeginTouchEvent& event =
                    events.beginEvents[i];

                const auto handleA =
                    reinterpret_cast<std::uintptr_t>(
                        b2Shape_GetUserData(event.sensorShapeId)
                        );

                const auto handleB =
                    reinterpret_cast<std::uintptr_t>(
                        b2Shape_GetUserData(event.visitorShapeId)
                        );

                if (handleA != 0 && handleB != 0) {
                    m_impl->contacts.push_back({
                        static_cast<PhysicsBodyHandle>(handleA),
                        static_cast<PhysicsBodyHandle>(handleB)
                        });
                }
            }

            m_impl->accumulator -= Impl::FIXED_TIME_STEP;
        }
    }

    const std::vector<PhysicsContact>&
        PhysicsWorld::getContacts() const noexcept {
        return m_impl->contacts;
    }

}

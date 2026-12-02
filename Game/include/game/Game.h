#pragma once

#include "game/Player.h"
#include <engine/Input.h>
#include <engine/Renderer.h>
#include <engine/ResourceManager.h>
#include <memory>
#include <engine/Background.h>
#include "game/Projectile.h"
#include <vector>
#include <glm/vec2.hpp>

namespace game {

    class Game {
    public:
        Game() = default;

        void initialize(engine::Renderer& renderer);

        bool update(const engine::Input& input, float deltaTime);

        void render(engine::Renderer& renderer);

    private:
        Player m_player;
        engine::ResourceManager m_resources;
        engine::Texture* m_shipTexture = nullptr;
		engine::Background m_background{ 1280.0f, 720.0f };
        std::vector<Projectile> m_projectiles;
        glm::vec2 m_lastViewportSize{ 0.0f, 0.0f };

        engine::Texture* m_missileTexture = nullptr;

        float m_fireCooldown = 0.0f;

        static constexpr float FIRE_INTERVAL = 0.25f;
    };

}

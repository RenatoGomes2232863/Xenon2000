#pragma once

#include "game/Player.h"
#include <engine/Input.h>
#include <engine/Renderer.h>
#include <engine/ResourceManager.h>
#include <engine/Background.h>
#include "game/Projectile.h"
#include <vector>
#include <glm/vec2.hpp>
#include "game/Enemy.h"
#include <random>
#include "game/Explosion.h"
#include <engine/PhysicsWorld.h>
#include "game/Loner.h"
#include "game/EnemyProjectile.h"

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
        engine::Texture* m_missileTexture = nullptr;
        engine::Texture* m_enemyTexture = nullptr;
        engine::Texture* m_explosionTexture = nullptr;
        engine::Texture* m_lonerTexture = nullptr;
        engine::Texture* m_enemyProjectileTexture = nullptr;

        engine::Background m_background{ 1280.0f, 720.0f };

        std::vector<Projectile> m_projectiles;
        std::vector<Enemy> m_enemies;
        std::vector<Explosion> m_explosions;
        std::vector<Loner> m_loners;
        std::vector<EnemyProjectile> m_enemyProjectiles;

        glm::vec2 m_lastViewportSize{ 0.0f, 0.0f };

        float m_fireCooldown = 0.0f;

        static constexpr float FIRE_INTERVAL = 0.25f;

        float m_enemySpawnTimer = 0.0f;

        std::mt19937 m_randomEngine{ std::random_device{}() };

        static constexpr float ENEMY_SPAWN_INTERVAL = 2.0f;
        static constexpr float ENEMY_SPEED = 100.0f;

        float m_invulnerabilityTimer = 0.0f;

        static constexpr float INVULNERABILITY_DURATION = 1.0f;

        bool m_gameOver = false;

        void restart();

        engine::PhysicsWorld m_physicsWorld;

        float m_lonerSpawnTimer = 0.0f;

        static constexpr float LONER_SPAWN_INTERVAL = 8.0f;
        static constexpr float LONER_SPEED = 100.0f;

        float m_lonerFireTimer = 0.0f;

        static constexpr float LONER_FIRE_INTERVAL = 2.0f;
        static constexpr float LONER_PROJECTILE_SPEED = 250.0f;
    };

}

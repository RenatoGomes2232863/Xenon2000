#include "game/Game.h"
#include <stdexcept>
#include <algorithm>
#include <glm/vec2.hpp>
#include <cmath>

namespace {

    bool checkCollision(
        const glm::vec2& positionA,
        const glm::vec2& sizeA,
        const glm::vec2& positionB,
        const glm::vec2& sizeB
    ) {
        return
            std::abs(positionA.x - positionB.x) <
            (sizeA.x + sizeB.x) * 0.5f
            &&
            std::abs(positionA.y - positionB.y) <
            (sizeA.y + sizeB.y) * 0.5f;
    }

}

namespace game {

    void Game::initialize(engine::Renderer& renderer) {
        m_shipTexture = &m_resources.loadTexture(
            renderer,
            "Assets/Ship1.bmp"
        );

        m_missileTexture = &m_resources.loadTexture(
            renderer,
            "Assets/Missile.bmp"
        );

        m_enemyTexture = &m_resources.loadTexture(
            renderer,
            "Assets/rusher.bmp"
        );

        m_explosionTexture = &m_resources.loadTexture(
            renderer,
            "Assets/explode64.bmp"
        );

        if (!m_shipTexture) {
            throw std::runtime_error(
                "Failed to load spaceship texture."
            );
        }

        m_lastViewportSize = renderer.getViewportSize();
    }

    bool Game::update(
        const engine::Input& input,
        float deltaTime
    ) {
        m_player.update(input, deltaTime, m_lastViewportSize);
        m_background.update(deltaTime);

        m_enemySpawnTimer += deltaTime;

        if (m_enemySpawnTimer >= ENEMY_SPAWN_INTERVAL) {
            m_enemySpawnTimer -= ENEMY_SPAWN_INTERVAL;

            if (m_lastViewportSize.x >= 64.0f) {
                std::uniform_real_distribution<float> distribution(
                    32.0f,
                    m_lastViewportSize.x - 32.0f
                );

                const float spawnX = distribution(m_randomEngine);

                m_enemies.emplace_back(
                    glm::vec2(spawnX, -16.0f),
                    ENEMY_SPEED
                );
            }
        }

        if (m_fireCooldown > 0.0f) {
            m_fireCooldown -= deltaTime;
        }

        if (input.isKeyDown(engine::Key::Space) &&
            m_fireCooldown <= 0.0f) {

            glm::vec2 missilePosition =
                m_player.getPosition() + glm::vec2(0.0f, -48.0f);

            m_projectiles.emplace_back(
                missilePosition,
                500.0f
            );

            m_fireCooldown = FIRE_INTERVAL;
        }

        m_projectiles.erase(
            std::remove_if(
                m_projectiles.begin(),
                m_projectiles.end(),
                [deltaTime](Projectile& projectile) {
                    return !projectile.update(deltaTime);
                }
            ),
            m_projectiles.end()
        );

        m_enemies.erase(
            std::remove_if(
                m_enemies.begin(),
                m_enemies.end(),
                [deltaTime, this](Enemy& enemy) {
                    return !enemy.update(
                        deltaTime,
                        m_lastViewportSize.y
                    );
                }
            ),
            m_enemies.end()
        );

        m_explosions.erase(
            std::remove_if(
                m_explosions.begin(),
                m_explosions.end(),
                [deltaTime](Explosion& explosion) {
                    return !explosion.update(deltaTime);
                }
            ),
            m_explosions.end()
        );

        for (auto projectile = m_projectiles.begin();
            projectile != m_projectiles.end();) {

            bool projectileHit = false;

            for (auto enemy = m_enemies.begin();
                enemy != m_enemies.end();) {

                if (checkCollision(
                    projectile->getPosition(),
                    projectile->getSize(),
                    enemy->getPosition(),
                    enemy->getSize()
                )) {

                    m_explosions.emplace_back(enemy->getPosition());
                    enemy = m_enemies.erase(enemy);

                    projectileHit = true;

                    break;
                }
                else {
                    ++enemy;
                }
            }

            if (projectileHit) {
                projectile = m_projectiles.erase(projectile);
            }
            else {
                ++projectile;
            }
        }

        return !input.isKeyDown(engine::Key::Escape);
    }

    void Game::render(engine::Renderer& renderer) {

        const glm::vec2 viewportSize = renderer.getViewportSize();

        if (m_lastViewportSize.x > 0.0f &&
            m_lastViewportSize.y > 0.0f &&
            (viewportSize.x != m_lastViewportSize.x ||
                viewportSize.y != m_lastViewportSize.y)) {

            const glm::vec2 oldPosition = m_player.getPosition();

            m_player.setPosition(glm::vec2(
                oldPosition.x * viewportSize.x / m_lastViewportSize.x,
                oldPosition.y * viewportSize.y / m_lastViewportSize.y
            ));
        }

        m_lastViewportSize = viewportSize;

        m_background.resize(viewportSize.x, viewportSize.y);
        m_background.render(renderer);

        if (m_enemyTexture) {
            for (const Enemy& enemy : m_enemies) {
                enemy.render(renderer, *m_enemyTexture);
            }
        }

        if (m_missileTexture) {
            for (const Projectile& projectile : m_projectiles) {
                projectile.render(renderer, *m_missileTexture);
            }
        }

        if (m_explosionTexture) {
            for (const Explosion& explosion : m_explosions) {
                explosion.render(renderer, *m_explosionTexture);
            }
        }

        if (m_shipTexture) {

            int frame = m_player.getAnimationFrame();

            if (frame >= 0 && frame <= 2) {
                frame = 2 - frame;
            }

            const float frameWidth = 1.0f / 7.0f;

            renderer.drawTextureRegion(
                *m_shipTexture,
                m_player.getPosition(),
                glm::vec2(64.0f, 64.0f),
                glm::vec2(
                    frame * frameWidth,
                    0.0f
                ),
                glm::vec2(frameWidth, 1.0f)
            );
        }
    }

}

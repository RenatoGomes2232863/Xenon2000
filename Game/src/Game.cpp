#include "game/Game.h"
#include <stdexcept>
#include <algorithm>
#include <glm/vec2.hpp>

namespace {


    void drawBitmapText(
        engine::Renderer& renderer,
        const char* text,
        const glm::vec2& position,
        float pixelSize,
        const glm::vec4& color
    ) {
        auto drawCharacter = [&](char character, float x, float y) {
            const char* rows[7] = {};

            switch (character) {
            case 'G':
                rows[0] = "01110";
                rows[1] = "10001";
                rows[2] = "10000";
                rows[3] = "10111";
                rows[4] = "10001";
                rows[5] = "10001";
                rows[6] = "01110";
                break;
            case 'A':
                rows[0] = "01110";
                rows[1] = "10001";
                rows[2] = "10001";
                rows[3] = "11111";
                rows[4] = "10001";
                rows[5] = "10001";
                rows[6] = "10001";
                break;
            case 'M':
                rows[0] = "10001";
                rows[1] = "11011";
                rows[2] = "10101";
                rows[3] = "10101";
                rows[4] = "10001";
                rows[5] = "10001";
                rows[6] = "10001";
                break;
            case 'E':
                rows[0] = "11111";
                rows[1] = "10000";
                rows[2] = "10000";
                rows[3] = "11110";
                rows[4] = "10000";
                rows[5] = "10000";
                rows[6] = "11111";
                break;
            case 'O':
                rows[0] = "01110";
                rows[1] = "10001";
                rows[2] = "10001";
                rows[3] = "10001";
                rows[4] = "10001";
                rows[5] = "10001";
                rows[6] = "01110";
                break;
            case 'V':
                rows[0] = "10001";
                rows[1] = "10001";
                rows[2] = "10001";
                rows[3] = "10001";
                rows[4] = "10001";
                rows[5] = "01010";
                rows[6] = "00100";
                break;
            case 'R':
                rows[0] = "11110";
                rows[1] = "10001";
                rows[2] = "10001";
                rows[3] = "11110";
                rows[4] = "10100";
                rows[5] = "10010";
                rows[6] = "10001";
                break;
            default:
                return;
            }

            for (int row = 0; row < 7; ++row) {
                for (int column = 0; column < 5; ++column) {
                    if (rows[row][column] == '1') {
                        renderer.drawRectangle(
                            glm::vec2(
                                x + column * pixelSize,
                                y + row * pixelSize
                            ),
                            glm::vec2(pixelSize, pixelSize),
                            color
                        );
                    }
                }
            }
            };

        float x = position.x;

        for (const char* character = text; *character != '\0'; ++character) {
            if (*character != ' ') {
                drawCharacter(*character, x, position.y);
            }

            x += pixelSize * 6.0f;
        }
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

        m_lonerTexture = &m_resources.loadTexture(
            renderer,
            "Assets/LonerA.bmp"
        );

        m_enemyProjectileTexture = &m_resources.loadTexture(
            renderer,
            "Assets/EnWeap6.bmp"
        );

        if (!m_shipTexture) {
            throw std::runtime_error(
                "Failed to load spaceship texture."
            );
        }

        m_lastViewportSize = renderer.getViewportSize();

        m_player.createPhysicsBody(m_physicsWorld);
    }

    bool Game::update(
        const engine::Input& input,
        float deltaTime

    ) {

        if (m_gameOver) {
            if (input.isKeyPressed(engine::Key::R)) {
                restart();
            }

            return !input.isKeyDown(engine::Key::Escape);
        }

        m_player.update(input, deltaTime, m_lastViewportSize);
        m_player.syncPhysicsBody(m_physicsWorld);
        m_background.update(deltaTime);
        

        if (m_invulnerabilityTimer > 0.0f) {
            m_invulnerabilityTimer -= deltaTime;

            if (m_invulnerabilityTimer < 0.0f) {
                m_invulnerabilityTimer = 0.0f;
            }
        }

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

                m_enemies.back().createPhysicsBody(m_physicsWorld);

            }
        }

        m_lonerSpawnTimer += deltaTime;

        if (m_loners.empty() &&
            m_lonerSpawnTimer >= LONER_SPAWN_INTERVAL) {

            const glm::vec2 position(
                32.0f,
                100.0f
            );

            m_loners.emplace_back(position, LONER_SPEED);

            m_loners.back().createPhysicsBody(m_physicsWorld);

            m_lonerSpawnTimer = 0.0f;
        }

        if (!m_loners.empty()) {

            m_lonerFireTimer += deltaTime;

            for (auto& loner : m_loners) {

                loner.update(deltaTime, m_lastViewportSize.x);
                loner.syncPhysicsBody(m_physicsWorld);

                if (m_lonerFireTimer >= LONER_FIRE_INTERVAL) {

                    const glm::vec2 firingPosition =
                        loner.getPosition() + glm::vec2(0.0f, 32.0f);

                    m_enemyProjectiles.emplace_back(
                        firingPosition,
                        m_player.getPosition(),
                        LONER_PROJECTILE_SPEED
                    );

                    m_enemyProjectiles.back().createPhysicsBody(m_physicsWorld);

                    m_lonerFireTimer = 0.0f;
                }
            }

        }
        else {
            m_lonerFireTimer = 0.0f;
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

            m_projectiles.back().createPhysicsBody(m_physicsWorld);
            m_fireCooldown = FIRE_INTERVAL;
        }

        for (auto it = m_projectiles.begin();
            it != m_projectiles.end();) {

            const bool alive = it->update(deltaTime);

            it->syncPhysicsBody(m_physicsWorld);

            if (!alive) {
                it->destroyPhysicsBody(m_physicsWorld);
                it = m_projectiles.erase(it);
            }
            else {
                ++it;
            }
        }

        for (auto it = m_enemies.begin();
            it != m_enemies.end();) {

            const bool alive = it->update(
                deltaTime,
                m_lastViewportSize.y
            );

            it->syncPhysicsBody(m_physicsWorld);

            if (!alive) {
                it->destroyPhysicsBody(m_physicsWorld);
                it = m_enemies.erase(it);
            }
            else {
                ++it;
            }
        }

        for (auto it = m_enemyProjectiles.begin();
            it != m_enemyProjectiles.end();) {

            if (!it->update(deltaTime, m_lastViewportSize)) {

                it->destroyPhysicsBody(m_physicsWorld);
                it = m_enemyProjectiles.erase(it);
            }
            else {

                it->syncPhysicsBody(m_physicsWorld);
                ++it;
            }
        }

        m_physicsWorld.step(deltaTime);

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
        for (const engine::PhysicsContact& contact : m_physicsWorld.getContacts()) {

            const auto playerHandle = m_player.getPhysicsBodyHandle();

            if (contact.bodyA == playerHandle ||
                contact.bodyB == playerHandle) {

                const auto otherHandle =
                    (contact.bodyA == playerHandle)
                    ? contact.bodyB
                    : contact.bodyA;

                auto enemyProjectile = std::find_if(
                    m_enemyProjectiles.begin(),
                    m_enemyProjectiles.end(),
                    [otherHandle](const EnemyProjectile& projectile) {
                        return projectile.getPhysicsBodyHandle() == otherHandle;
                    }
                );

                if (enemyProjectile != m_enemyProjectiles.end()) {

                    m_explosions.emplace_back(enemyProjectile->getPosition());

                    enemyProjectile->destroyPhysicsBody(m_physicsWorld);

                    m_enemyProjectiles.erase(enemyProjectile);

                    if (m_invulnerabilityTimer <= 0.0f) {
                        m_player.takeDamage(1);
                        m_invulnerabilityTimer = INVULNERABILITY_DURATION;
                    }

                    continue;
                }
            }

            auto loner = std::find_if(
                m_loners.begin(),
                m_loners.end(),
                [&contact](const Loner& candidate) {
                    const auto handle = candidate.getPhysicsBodyHandle();

                    return handle == contact.bodyA ||
                        handle == contact.bodyB;
                }
            );


            if (loner != m_loners.end()) {

                const auto lonerHandle = loner->getPhysicsBodyHandle();

                const auto otherHandle =
                    (contact.bodyA == lonerHandle)
                    ? contact.bodyB
                    : contact.bodyA;

                auto projectile = std::find_if(
                    m_projectiles.begin(),
                    m_projectiles.end(),
                    [otherHandle](const Projectile& candidate) {
                        return candidate.getPhysicsBodyHandle() == otherHandle;
                    }
                );

                if (projectile != m_projectiles.end()) {

                    m_explosions.emplace_back(loner->getPosition());

                    projectile->destroyPhysicsBody(m_physicsWorld);
                    loner->destroyPhysicsBody(m_physicsWorld);

                    m_projectiles.erase(projectile);
                    m_loners.erase(loner);

                    m_lonerFireTimer = 0.0f;

                    continue;
                }

                if (otherHandle == m_player.getPhysicsBodyHandle()) {

                    if (m_invulnerabilityTimer <= 0.0f) {

                        m_player.takeDamage(1);
                        m_invulnerabilityTimer = INVULNERABILITY_DURATION;

                        m_explosions.emplace_back(loner->getPosition());

                        loner->destroyPhysicsBody(m_physicsWorld);
                        m_loners.erase(loner);

                        m_lonerFireTimer = 0.0f;
                    }

                    continue;
                }
            }


            auto enemy = std::find_if(
                m_enemies.begin(),
                m_enemies.end(),
                [&contact](const Enemy& candidate) {
                    const auto handle = candidate.getPhysicsBodyHandle();

                    return handle == contact.bodyA ||
                        handle == contact.bodyB;
                }
            );

            if (enemy == m_enemies.end()) {
                continue;
            }

            const engine::PhysicsBodyHandle enemyHandle =
                enemy->getPhysicsBodyHandle();

            const engine::PhysicsBodyHandle otherHandle =
                (contact.bodyA == enemyHandle)
                ? contact.bodyB
                : contact.bodyA;

            auto projectile = std::find_if(
                m_projectiles.begin(),
                m_projectiles.end(),
                [otherHandle](const Projectile& candidate) {
                    return candidate.getPhysicsBodyHandle() == otherHandle;
                }
            );

            if (projectile != m_projectiles.end()) {

                m_explosions.emplace_back(enemy->getPosition());

                projectile->destroyPhysicsBody(m_physicsWorld);
                enemy->destroyPhysicsBody(m_physicsWorld);

                m_projectiles.erase(projectile);
                m_enemies.erase(enemy);

                continue;
            }

            if (otherHandle == m_player.getPhysicsBodyHandle() &&
                m_invulnerabilityTimer <= 0.0f) {

                m_player.takeDamage(1);

                m_invulnerabilityTimer = INVULNERABILITY_DURATION;

                enemy->destroyPhysicsBody(m_physicsWorld);
                m_enemies.erase(enemy);
            }
        }

        if (!m_player.isAlive()) {
            m_gameOver = true;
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

        if (m_lonerTexture != nullptr) {
            for (const auto& loner : m_loners) {
                loner.render(renderer, *m_lonerTexture);
            }
        }

        if (m_missileTexture) {
            for (const Projectile& projectile : m_projectiles) {
                projectile.render(renderer, *m_missileTexture);
            }
        }

        if (m_enemyProjectileTexture != nullptr) {
            for (const auto& projectile : m_enemyProjectiles) {
                projectile.render(renderer, *m_enemyProjectileTexture);
            }
        }

        if (m_explosionTexture) {
            for (const Explosion& explosion : m_explosions) {
                explosion.render(renderer, *m_explosionTexture);
            }
        }


        if (m_shipTexture) {

            const bool showPlayer =
                m_invulnerabilityTimer <= 0.0f ||
                static_cast<int>(m_invulnerabilityTimer * 10.0f) % 2 == 0;

            if (showPlayer) {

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
                    glm::vec2(frameWidth, 1.0f),
                    m_player.getRotation()
                );
            }
        }


        const int maxHealth = 3;
        const int currentHealth = m_player.getHealth();

        for (int i = 0; i < maxHealth; ++i) {
            const glm::vec2 position(
                24.0f + i * 28.0f,
                24.0f
            );

            const glm::vec2 size(18.0f, 18.0f);

            const glm::vec4 color = (i < currentHealth)
                ? glm::vec4(0.2f, 1.0f, 0.2f, 1.0f)
                : glm::vec4(0.3f, 0.3f, 0.3f, 1.0f);

            renderer.drawRectangle(position, size, color);
        }

        if (m_gameOver) {
            const float pixelSize = 8.0f;
            const float textWidth = 9.0f * pixelSize * 6.0f;
            const float textHeight = 7.0f * pixelSize;

            const glm::vec2 textPosition(
                (viewportSize.x - textWidth) * 0.5f,
                (viewportSize.y - textHeight) * 0.5f
            );

            drawBitmapText(
                renderer,
                "GAME OVER",
                textPosition,
                pixelSize,
                glm::vec4(1.0f, 0.1f, 0.1f, 1.0f)
            );
        }

    }

    void Game::restart() {

        m_player.resetPhysicsBody(m_physicsWorld);

        for (Projectile& projectile : m_projectiles) {
            projectile.destroyPhysicsBody(m_physicsWorld);
        }

        for (Enemy& enemy : m_enemies) {
            enemy.destroyPhysicsBody(m_physicsWorld);
        }

        for (auto& loner : m_loners) {
            loner.destroyPhysicsBody(m_physicsWorld);
        }

        for (auto& projectile : m_enemyProjectiles) {
            projectile.destroyPhysicsBody(m_physicsWorld);
        }

        m_enemyProjectiles.clear();

        m_lonerFireTimer = 0.0f;

        m_loners.clear();
        m_lonerSpawnTimer = 0.0f;

        m_projectiles.clear();
        m_enemies.clear();
        m_explosions.clear();

        m_fireCooldown = 0.0f;
        m_enemySpawnTimer = 0.0f;
        m_invulnerabilityTimer = 0.0f;

        m_gameOver = false;
    }

}

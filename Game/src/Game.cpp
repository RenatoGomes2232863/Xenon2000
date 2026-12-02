#include "game/Game.h"
#include <stdexcept>
#include <algorithm>
#include <glm/vec2.hpp>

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

        if (!m_shipTexture) {
            throw std::runtime_error(
                "Failed to load spaceship texture."
            );
        }
    }

    bool Game::update(
        const engine::Input& input,
        float deltaTime
    ) {
        m_player.update(input, deltaTime, m_lastViewportSize);
        m_background.update(deltaTime);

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

        if (m_missileTexture) {
            for (const Projectile& projectile : m_projectiles) {
                projectile.render(renderer, *m_missileTexture);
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

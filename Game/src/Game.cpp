#include "game/Game.h"
#include <stdexcept>

namespace game {

    void Game::initialize(engine::Renderer& renderer) {
        m_shipTexture = &m_resources.loadTexture(
            renderer,
            "Assets/Ship1.bmp"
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
        m_player.update(input, deltaTime);

        return !input.isKeyDown(engine::Key::Escape);
    }

    void Game::render(engine::Renderer& renderer) {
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

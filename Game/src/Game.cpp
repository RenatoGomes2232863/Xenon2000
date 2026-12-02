#include "game/Game.h"
#include <stdexcept>

namespace game {

    void Game::initialize(engine::Renderer& renderer) {
        m_shipTexture = renderer.createTexture(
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
            renderer.drawTextureRegion(
                *m_shipTexture,
                m_player.getPosition(),
                glm::vec2(64.0f, 64.0f),
                glm::vec2(0.0f, 0.0f),
                glm::vec2(1.0f / 7.0f, 1.0f)
            );
        }
    }

}

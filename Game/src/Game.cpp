#include "game/Game.h"

namespace game {

    bool Game::update(
        const engine::Input& input,
        float deltaTime
    ) {
        m_player.update(input, deltaTime);

        return !input.isKeyDown(engine::Key::Escape);
    }

    void Game::render(engine::Renderer& renderer) {
        renderer.drawRectangle(
            m_player.getPosition(),
            glm::vec2(50.0f, 50.0f),
            glm::vec4(0.2f, 0.8f, 1.0f, 1.0f)
        );
    }

}
#include "game/Game.h"

namespace game {

    bool Game::update(const engine::Input& input, float deltaTime) {
        m_player.update(input, deltaTime);

        return !input.isKeyDown(engine::Key::Escape);
    }

}

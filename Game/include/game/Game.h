#pragma once

#include "game/Player.h"

#include <engine/Input.h>

namespace game {

    class Game {
    public:
        Game() = default;

        bool update(const engine::Input& input, float deltaTime);

    private:
        Player m_player;
    };

}

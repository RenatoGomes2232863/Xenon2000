#pragma once

#include "game/Player.h"
#include <engine/Input.h>
#include <engine/Renderer.h>

namespace game {

    class Game {
    public:
        Game() = default;

        bool update(
            const engine::Input& input,
            float deltaTime,
            engine::Renderer& renderer
        );

    private:
        Player m_player;
    };

}
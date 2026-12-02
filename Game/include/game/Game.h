#pragma once

#include "game/Player.h"
#include <engine/Input.h>
#include <engine/Renderer.h>
#include <engine/Texture.h>

#include <memory>

namespace game {

    class Game {
    public:
        Game() = default;

        void initialize(engine::Renderer& renderer);

        bool update(const engine::Input& input, float deltaTime);

        void render(engine::Renderer& renderer);

    private:
        Player m_player;
        std::unique_ptr<engine::Texture> m_shipTexture;
    };

}

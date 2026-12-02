#pragma once

#include "game/Player.h"
#include <engine/Input.h>
#include <engine/Renderer.h>
#include <engine/ResourceManager.h>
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
        engine::ResourceManager m_resources;
        engine::Texture* m_shipTexture = nullptr;
    };

}

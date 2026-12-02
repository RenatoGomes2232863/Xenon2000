#include <engine/Application.h>
#include "game/Game.h"
#include <exception>
#include <iostream>

int main() {
    try {
        engine::Application application;
        game::Game game;

        return application.run(
            [&game](engine::Renderer& renderer) {
                game.initialize(renderer);
            },
            [&game](const engine::Input& input, float deltaTime) {
                return game.update(input, deltaTime);
            },
            [&game](engine::Renderer& renderer) {
                game.render(renderer);
            }
        );
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << '\n';
        return 1;
    }
}

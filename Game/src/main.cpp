#include <engine/Application.h>
#include "game/Game.h"
#include <exception>
#include <iostream>

int main() {
    try {
        engine::Application application;
        game::Game game;

        return application.run(
            [&game](
                const engine::Input& input,
                float deltaTime,
                engine::Renderer& renderer
                ) {
                    return game.update(input, deltaTime, renderer);
            }
        );
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << '\n';
        return 1;
    }
}

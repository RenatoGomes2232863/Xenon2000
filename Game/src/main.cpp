#include <engine/Application.h>

#include <exception>
#include <iostream>

int main() {
    try {
        engine::Application application;

        return application.run([](const engine::Input& input) {
            if (input.isKeyDown(engine::Key::W)) {
                std::cout << "W is being held\n";
            }

            return !input.isKeyDown(engine::Key::Escape);
            });
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << '\n';
        return 1;
    }
}
#include <engine/Application.h>

#include <exception>
#include <iostream>

int main() {
    try {
        engine::Application application;

        return application.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal error: "
            << e.what() << '\n';

        return 1;
    }
}

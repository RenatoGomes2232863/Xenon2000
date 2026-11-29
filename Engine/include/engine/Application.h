
#pragma once

#include <memory>

namespace engine {

    class Application {
    public:
        Application();
        ~Application();

        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;

        int run();

    private:
        class Impl;
        std::unique_ptr<Impl> m_impl;
    };

}

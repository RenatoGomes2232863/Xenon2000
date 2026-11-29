#pragma once

#include <memory>
#include <functional>
#include "engine/Input.h"

namespace engine {

    class Renderer;

    class Application {
    public:
        using UpdateCallback = std::function<bool(const Input&, float, Renderer&)>;
        Application();
        ~Application();

        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;

        int run(const UpdateCallback& update);

        const Input& getInput() const noexcept;

    private:
        class Impl;
        std::unique_ptr<Impl> m_impl;
    };

}
#pragma once

#include <memory>
#include <functional>
#include "engine/Input.h"

namespace engine {

    class Renderer;

    class Application {
    public:
        using InitCallback =
            std::function<void(Renderer&)>;

        using UpdateCallback =
            std::function<bool(const Input&, float)>;

        using RenderCallback =
            std::function<void(Renderer&)>;

        Application();
        ~Application();

        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;

        int run(
            const InitCallback& init,
            const UpdateCallback& update,
            const RenderCallback& render
        );

        const Input& getInput() const noexcept;

    private:
        class Impl;
        std::unique_ptr<Impl> m_impl;
    };

}

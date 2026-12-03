#include "engine/Application.h"
#include <SDL3/SDL.h>
#include <glad/glad.h>
#include <stdexcept>
#include <string>
#include "engine/Renderer.h"
#include "engine/OpenGLRenderer.h"
#include <cmath>

namespace engine {

    class Application::Impl {

    public:
        std::unique_ptr<Renderer> renderer;
        Input input;

        SDL_Window* window = nullptr;
        SDL_GLContext context = nullptr;
        SDL_Gamepad* gamepad = nullptr;
        bool sdlInitialized = false;

        Impl() {
            try {
                if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
                    throw std::runtime_error(
                        std::string("SDL initialization failed: ")
                        + SDL_GetError()
                    );
                }

                sdlInitialized = true;

                int gamepadCount = 0;
                SDL_JoystickID* gamepadIds = SDL_GetGamepads(&gamepadCount);

                if (gamepadIds != nullptr) {
                    for (int i = 0; i < gamepadCount; ++i) {
                        gamepad = SDL_OpenGamepad(gamepadIds[i]);

                        if (gamepad != nullptr) {
                            break;
                        }
                    }

                    SDL_free(gamepadIds);
                }

                SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
                SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
                SDL_GL_SetAttribute(
                    SDL_GL_CONTEXT_PROFILE_MASK,
                    SDL_GL_CONTEXT_PROFILE_CORE
                );
                SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

                window = SDL_CreateWindow(
                    "Xenon 2000 - Game Engine",
                    1280,
                    720,
                    SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
                );

                if (!window) {
                    throw std::runtime_error(
                        std::string("Window creation failed: ")
                        + SDL_GetError()
                    );
                }

                context = SDL_GL_CreateContext(window);

                if (!context) {
                    throw std::runtime_error(
                        std::string("OpenGL context failed: ")
                        + SDL_GetError()
                    );
                }

                if (!gladLoadGLLoader(
                    reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress)
                )) {
                    throw std::runtime_error("GLAD initialization failed");
                }

                renderer = std::make_unique<OpenGLRenderer>();

                SDL_GL_SetSwapInterval(1);
            }
            catch (...) {
                cleanup();
                throw;
            }
        }

        ~Impl() {
            cleanup();
        }

        void cleanup() noexcept {
            renderer.reset();

            if (context) {
                SDL_GL_DestroyContext(context);
                context = nullptr;
            }

            if (window) {
                SDL_DestroyWindow(window);
                window = nullptr;
            }

            if (gamepad != nullptr) {
                SDL_CloseGamepad(gamepad);
                gamepad = nullptr;
            }

            if (sdlInitialized) {
                SDL_Quit();
                sdlInitialized = false;
            }
        }
    };

    Application::Application()
        : m_impl(std::make_unique<Impl>()) {
    }

    Application::~Application() = default;



    int Application::run(
        const Application::InitCallback& init,
        const Application::UpdateCallback& update,
        const Application::RenderCallback& render
    ) {
        init(*m_impl->renderer);

        bool running = true;
        Uint64 lastCounter = SDL_GetPerformanceCounter();

        while (running) {
            m_impl->input.update();

            Uint64 currentCounter = SDL_GetPerformanceCounter();

            float deltaTime = static_cast<float>(
                currentCounter - lastCounter
                ) / static_cast<float>(SDL_GetPerformanceFrequency());

            lastCounter = currentCounter;

            SDL_Event event;


            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT) {
                    running = false;
                }

                if (event.type == SDL_EVENT_KEY_DOWN ||
                    event.type == SDL_EVENT_KEY_UP) {

                    const bool pressed =
                        event.type == SDL_EVENT_KEY_DOWN;

                    switch (event.key.key) {
                    case SDLK_W:
                        m_impl->input.setKeyDown(Key::W, pressed);
                        break;
                    case SDLK_A:
                        m_impl->input.setKeyDown(Key::A, pressed);
                        break;
                    case SDLK_S:
                        m_impl->input.setKeyDown(Key::S, pressed);
                        break;
                    case SDLK_D:
                        m_impl->input.setKeyDown(Key::D, pressed);
                        break;
                    case SDLK_SPACE:
                        m_impl->input.setKeyDown(Key::Space, pressed);
                        break;
                    case SDLK_ESCAPE:
                        m_impl->input.setKeyDown(Key::Escape, pressed);
                        break;
                    case SDLK_UP:
                        m_impl->input.setKeyDown(Key::Up, pressed);
                        break;
                    case SDLK_DOWN:
                        m_impl->input.setKeyDown(Key::Down, pressed);
                        break;
                    case SDLK_LEFT:
                        m_impl->input.setKeyDown(Key::Left, pressed);
                        break;
                    case SDLK_RIGHT:
                        m_impl->input.setKeyDown(Key::Right, pressed);
                        break;
                    case SDLK_R:
                        m_impl->input.setKeyDown(Key::R, pressed);
                        break;
                    default:
                        break;
                    }
                }

                if (event.type == SDL_EVENT_GAMEPAD_ADDED) {
                    if (m_impl->gamepad == nullptr) {
                        m_impl->gamepad =
                            SDL_OpenGamepad(event.gdevice.which);
                    }
                }

                if (event.type == SDL_EVENT_GAMEPAD_REMOVED) {
                    if (m_impl->gamepad != nullptr &&
                        SDL_GetGamepadID(m_impl->gamepad) ==
                        event.gdevice.which) {

                        SDL_CloseGamepad(m_impl->gamepad);
                        m_impl->gamepad = nullptr;

                        m_impl->input.setMovementAxis(0.0f, 0.0f);

                        m_impl->input.setKeyDown(Key::Space, false);
                        m_impl->input.setKeyDown(Key::Up, false);
                        m_impl->input.setKeyDown(Key::Down, false);
                        m_impl->input.setKeyDown(Key::Left, false);
                        m_impl->input.setKeyDown(Key::Right, false);
                    }
                }

                if (event.type == SDL_EVENT_GAMEPAD_AXIS_MOTION &&
                    m_impl->gamepad != nullptr &&
                    event.gaxis.which ==
                    SDL_GetGamepadID(m_impl->gamepad)) {

                    if (event.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX ||
                        event.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY) {

                        float x = m_impl->input.getMovementAxisX();
                        float y = m_impl->input.getMovementAxisY();

                        float value =
                            static_cast<float>(event.gaxis.value) / 32767.0f;

                        if (std::abs(value) < 0.20f) {
                            value = 0.0f;
                        }

                        if (event.gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX) {
                            x = value;
                        }
                        else {
                            y = value;
                        }

                        m_impl->input.setMovementAxis(x, y);
                    }
                }

                if ((event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN ||
                    event.type == SDL_EVENT_GAMEPAD_BUTTON_UP) &&
                    m_impl->gamepad != nullptr &&
                    event.gbutton.which ==
                    SDL_GetGamepadID(m_impl->gamepad)) {

                    const bool pressed =
                        event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN;

                    switch (event.gbutton.button) {
                    case SDL_GAMEPAD_BUTTON_SOUTH:
                        m_impl->input.setKeyDown(Key::Space, pressed);
                        break;

                    case SDL_GAMEPAD_BUTTON_DPAD_UP:
                        m_impl->input.setKeyDown(Key::Up, pressed);
                        break;

                    case SDL_GAMEPAD_BUTTON_DPAD_DOWN:
                        m_impl->input.setKeyDown(Key::Down, pressed);
                        break;

                    case SDL_GAMEPAD_BUTTON_DPAD_LEFT:
                        m_impl->input.setKeyDown(Key::Left, pressed);
                        break;

                    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT:
                        m_impl->input.setKeyDown(Key::Right, pressed);
                        break;

                    default:
                        break;
                    }
                }
            }


            if (!running) {
                break;
            }

            if (!update(m_impl->input, deltaTime)) {
                running = false;
                break;
            }

            int width = 0;
            int height = 0;

            SDL_GetWindowSizeInPixels(
                m_impl->window,
                &width,
                &height
            );

            glViewport(0, 0, width, height);

            glClearColor(0.05f, 0.05f, 0.12f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            render(*m_impl->renderer);

            SDL_GL_SwapWindow(m_impl->window);
        }

        return 0;
    }



    const Input& Application::getInput() const noexcept {
        return m_impl->input;
    }

}

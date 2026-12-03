#pragma once

#include <array>
#include <cstddef>

namespace engine {

    enum class Key {
        W,
        A,
        S,
        D,
        Space,
        Escape,
        Up,
        Down,
        Left,
        Right,
        R,
        Count
    };

    class Input {
    public:
        bool isKeyDown(Key key) const noexcept;
        bool isKeyPressed(Key key) const noexcept;
        bool isKeyReleased(Key key) const noexcept;

        void update() noexcept;

        void setKeyDown(Key key, bool pressed) noexcept;

        float getMovementAxisX() const noexcept;
        float getMovementAxisY() const noexcept;

        void setMovementAxis(float x, float y) noexcept;

    private:
        std::array<bool, static_cast<std::size_t>(Key::Count)> m_keys{};
        std::array<bool, static_cast<std::size_t>(Key::Count)> m_pressedKeys{};
        std::array<bool, static_cast<std::size_t>(Key::Count)> m_releasedKeys{};

        float m_movementAxisX = 0.0f;
        float m_movementAxisY = 0.0f;
    };

}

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
        Count
    };

    class Input {
    public:
        bool isKeyDown(Key key) const noexcept;

        void setKeyDown(Key key, bool pressed) noexcept;

    private:
        std::array<bool, static_cast<std::size_t>(Key::Count)> m_keys{};
    };

}
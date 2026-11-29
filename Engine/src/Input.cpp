#include "engine/Input.h"

namespace engine {

    bool Input::isKeyDown(Key key) const noexcept {
        const auto index = static_cast<std::size_t>(key);

        if (index >= m_keys.size()) {
            return false;
        }

        return m_keys[index];
    }

    void Input::setKeyDown(Key key, bool pressed) noexcept {
        const auto index = static_cast<std::size_t>(key);

        if (index < m_keys.size()) {
            m_keys[index] = pressed;
        }
    }

}
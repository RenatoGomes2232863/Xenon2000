#include "engine/Input.h"
#include <algorithm>

namespace engine {

    bool Input::isKeyDown(Key key) const noexcept {
        const auto index = static_cast<std::size_t>(key);

        if (index >= m_keys.size()) {
            return false;
        }

        return m_keys[index];
    }

    bool Input::isKeyPressed(Key key) const noexcept {
        const auto index = static_cast<std::size_t>(key);

        if (index >= m_pressedKeys.size()) {
            return false;
        }

        return m_pressedKeys[index];
    }

    bool Input::isKeyReleased(Key key) const noexcept {
        const auto index = static_cast<std::size_t>(key);

        if (index >= m_releasedKeys.size()) {
            return false;
        }

        return m_releasedKeys[index];
    }

    void Input::update() noexcept {
        m_pressedKeys.fill(false);
        m_releasedKeys.fill(false);
    }

    void Input::setKeyDown(Key key, bool pressed) noexcept {
        const auto index = static_cast<std::size_t>(key);

        if (index >= m_keys.size()) {
            return;
        }

        if (pressed && !m_keys[index]) {
            m_pressedKeys[index] = true;
        }

        if (!pressed && m_keys[index]) {
            m_releasedKeys[index] = true;
        }

        m_keys[index] = pressed;
    }

    float Input::getMovementAxisX() const noexcept {
        return m_movementAxisX;
    }

    float Input::getMovementAxisY() const noexcept {
        return m_movementAxisY;
    }

    void Input::setMovementAxis(float x, float y) noexcept {
        m_movementAxisX = std::clamp(x, -1.0f, 1.0f);
        m_movementAxisY = std::clamp(y, -1.0f, 1.0f);
    }

}

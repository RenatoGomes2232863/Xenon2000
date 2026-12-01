#pragma once

#include "engine/Texture.h"
#include <memory>
#include <string>

namespace engine {

    class OpenGLTexture final : public Texture {
    public:
        explicit OpenGLTexture(const std::string& filePath);
        ~OpenGLTexture() override;

        OpenGLTexture(const OpenGLTexture&) = delete;
        OpenGLTexture& operator=(const OpenGLTexture&) = delete;

        int getWidth() const noexcept override;
        int getHeight() const noexcept override;

    private:
        class Impl;
        std::unique_ptr<Impl> m_impl;
    };

}

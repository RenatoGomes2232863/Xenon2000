#include "engine/OpenGLTexture.h"
#include <SDL3/SDL.h>
#include <glad/glad.h>
#include <memory>
#include <stdexcept>
#include <string>

namespace engine {

    class OpenGLTexture::Impl {
    public:
        GLuint textureId = 0;
        int width = 0;
        int height = 0;

        explicit Impl(const std::string& filePath) {
            std::unique_ptr<SDL_Surface, decltype(&SDL_DestroySurface)> original(
                SDL_LoadBMP(filePath.c_str()),
                SDL_DestroySurface
            );

            if (!original) {
                throw std::runtime_error(
                    "Failed to load BMP '" + filePath + "': " + SDL_GetError()
                );
            }

            std::unique_ptr<SDL_Surface, decltype(&SDL_DestroySurface)> surface(
                SDL_ConvertSurface(original.get(), SDL_PIXELFORMAT_RGBA32),
                SDL_DestroySurface
            );

            if (!surface) {
                throw std::runtime_error(
                    "Failed to convert BMP '" + filePath + "': " + SDL_GetError()
                );
            }

            width = surface->w;
            height = surface->h;

            const bool mustUnlock = SDL_MUSTLOCK(surface.get());

            if (mustUnlock && !SDL_LockSurface(surface.get())) {
                throw std::runtime_error(
                    "Failed to lock BMP surface: " + std::string(SDL_GetError())
                );
            }

            auto* pixels = static_cast<unsigned char*>(surface->pixels);

            for (int y = 0; y < height; ++y) {
                auto* row = pixels + y * surface->pitch;

                for (int x = 0; x < width; ++x) {
                    auto* pixel = row + x * 4;

                    if (pixel[0] == 255 &&
                        pixel[1] == 0 &&
                        pixel[2] == 255) {
                        pixel[3] = 0;
                    }
                }
            }

            if (mustUnlock) {
                SDL_UnlockSurface(surface.get());
            }

            glGenTextures(1, &textureId);
            glBindTexture(GL_TEXTURE_2D, textureId);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
            glPixelStorei(GL_UNPACK_ROW_LENGTH, surface->pitch / 4);

            glTexImage2D(
                GL_TEXTURE_2D,
                0,
                GL_RGBA,
                width,
                height,
                0,
                GL_RGBA,
                GL_UNSIGNED_BYTE,
                surface->pixels
            );

            glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
            glBindTexture(GL_TEXTURE_2D, 0);

            if (textureId == 0) {
                throw std::runtime_error("Failed to create OpenGL texture.");
            }
        }

        ~Impl() {
            if (textureId != 0) {
                glDeleteTextures(1, &textureId);
            }
        }
    };

    OpenGLTexture::OpenGLTexture(const std::string& filePath)
        : m_impl(std::make_unique<Impl>(filePath)) {
    }

    OpenGLTexture::~OpenGLTexture() = default;
    unsigned int OpenGLTexture::getTextureId() const noexcept {
        return m_impl->textureId;
    }

    int OpenGLTexture::getWidth() const noexcept {
        return m_impl->width;
    }

    int OpenGLTexture::getHeight() const noexcept {
        return m_impl->height;
    }

}

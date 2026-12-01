#include "engine/OpenGLRenderer.h"
#include <glad/glad.h>
#include <stdexcept>
#include <string>
#include <vector>

namespace engine {

    namespace {

        GLuint compileShader(GLenum type, const char* source) {
            GLuint shader = glCreateShader(type);
            glShaderSource(shader, 1, &source, nullptr);
            glCompileShader(shader);

            GLint success = GL_FALSE;
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

            if (!success) {
                GLint logLength = 0;
                glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);

                std::vector<char> log(logLength > 0 ? logLength : 1);
                glGetShaderInfoLog(shader, logLength, nullptr, log.data());

                glDeleteShader(shader);

                throw std::runtime_error(
                    std::string("Shader compilation failed: ") + log.data()
                );
            }

            return shader;
        }

        GLuint createShaderProgram() {
            const char* vertexSource = R"(
        #version 330 core

        layout (location = 0) in vec2 aPosition;

        uniform vec2 uPosition;
        uniform vec2 uSize;
        uniform vec2 uViewportSize;

        void main() {
            vec2 pixelPosition = uPosition + aPosition * uSize;

            float x = (pixelPosition.x / uViewportSize.x) * 2.0 - 1.0;
            float y = 1.0 - (pixelPosition.y / uViewportSize.y) * 2.0;

            gl_Position = vec4(x, y, 0.0, 1.0);
        }
    )";

            const char* fragmentSource = R"(
        #version 330 core

        uniform vec4 uColor;

        out vec4 FragColor;

        void main() {
            FragColor = uColor;
        }
    )";

            GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
            GLuint fragmentShader = 0;
            GLuint program = 0;

            try {
                fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);

                program = glCreateProgram();
                glAttachShader(program, vertexShader);
                glAttachShader(program, fragmentShader);
                glLinkProgram(program);

                GLint success = GL_FALSE;
                glGetProgramiv(program, GL_LINK_STATUS, &success);

                if (!success) {
                    GLint logLength = 0;
                    glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);

                    std::vector<char> log(logLength > 0 ? logLength : 1);
                    glGetProgramInfoLog(program, logLength, nullptr, log.data());

                    throw std::runtime_error(
                        std::string("Shader linking failed: ") + log.data()
                    );
                }
            }
            catch (...) {
                if (program) {
                    glDeleteProgram(program);
                }

                if (fragmentShader) {
                    glDeleteShader(fragmentShader);
                }

                glDeleteShader(vertexShader);
                throw;
            }

            glDetachShader(program, vertexShader);
            glDetachShader(program, fragmentShader);

            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);

            return program;
        }

    }

    class OpenGLRenderer::Impl {
    public:
        GLuint vertexArray = 0;
        GLuint vertexBuffer = 0;
        GLuint shaderProgram = 0;

        GLint positionLocation = -1;
        GLint sizeLocation = -1;
        GLint viewportLocation = -1;
        GLint colorLocation = -1;

        Impl() {
            const float vertices[] = {
                -0.5f, -0.5f,
                 0.5f, -0.5f,
                 0.5f,  0.5f,

                -0.5f, -0.5f,
                 0.5f,  0.5f,
                -0.5f,  0.5f
            };

            shaderProgram = createShaderProgram();

            positionLocation = glGetUniformLocation(
                shaderProgram, "uPosition"
            );

            sizeLocation = glGetUniformLocation(
                shaderProgram, "uSize"
            );

            viewportLocation = glGetUniformLocation(
                shaderProgram, "uViewportSize"
            );

            colorLocation = glGetUniformLocation(
                shaderProgram, "uColor"
            );

            glGenVertexArrays(1, &vertexArray);
            glGenBuffers(1, &vertexBuffer);

            glBindVertexArray(vertexArray);
            glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);

            glBufferData(
                GL_ARRAY_BUFFER,
                sizeof(vertices),
                vertices,
                GL_STATIC_DRAW
            );

            glVertexAttribPointer(
                0,
                2,
                GL_FLOAT,
                GL_FALSE,
                2 * sizeof(float),
                nullptr
            );

            glEnableVertexAttribArray(0);

            glBindVertexArray(0);
            glBindBuffer(GL_ARRAY_BUFFER, 0);

            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        }

        ~Impl() {
            if (vertexBuffer) {
                glDeleteBuffers(1, &vertexBuffer);
            }

            if (vertexArray) {
                glDeleteVertexArrays(1, &vertexArray);
            }

            if (shaderProgram) {
                glDeleteProgram(shaderProgram);
            }
        }
    };

    OpenGLRenderer::OpenGLRenderer()
        : m_impl(std::make_unique<Impl>()) {
    }

    OpenGLRenderer::~OpenGLRenderer() = default;

    void OpenGLRenderer::drawRectangle(
        const glm::vec2& position,
        const glm::vec2& size,
        const glm::vec4& color
    ) {
        GLint viewport[4] = {};
        glGetIntegerv(GL_VIEWPORT, viewport);

        if (viewport[2] <= 0 || viewport[3] <= 0) {
            return;
        }

        glUseProgram(m_impl->shaderProgram);

        glUniform2f(
            m_impl->positionLocation,
            position.x,
            position.y
        );

        glUniform2f(
            m_impl->sizeLocation,
            size.x,
            size.y
        );

        glUniform2f(
            m_impl->viewportLocation,
            static_cast<float>(viewport[2]),
            static_cast<float>(viewport[3])
        );

        glUniform4f(
            m_impl->colorLocation,
            color.r,
            color.g,
            color.b,
            color.a
        );

        glBindVertexArray(m_impl->vertexArray);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);
    }

}

#include "engine/OpenGLRenderer.h"
#include "engine/OpenGLTexture.h"
#include <glad/glad.h>
#include <stdexcept>
#include <string>
#include <vector>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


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
    layout (location = 1) in vec2 aTexCoord;

    uniform mat4 uProjection;
    uniform mat4 uModel;

    out vec2 TexCoord;

    void main() {
        gl_Position = uProjection * uModel * vec4(aPosition, 0.0, 1.0);
        TexCoord = aTexCoord;
    }
)";

            const char* fragmentSource = R"(
        #version 330 core

        in vec2 TexCoord;

        uniform vec4 uColor;
        uniform sampler2D uTexture;
        uniform bool uUseTexture;

        out vec4 FragColor;

        void main() {
            if (uUseTexture) {
                FragColor = texture(uTexture, TexCoord);
            }
            else {
                FragColor = uColor;
            }
        }
    )";

            GLuint vertexShader = compileShader(
                GL_VERTEX_SHADER, vertexSource
            );

            GLuint fragmentShader = 0;
            GLuint program = 0;

            try {
                fragmentShader = compileShader(
                    GL_FRAGMENT_SHADER, fragmentSource
                );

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

        GLint projectionLocation = -1;
        GLint modelLocation = -1;
        GLint colorLocation = -1;
        GLint useTextureLocation = -1;
        GLint textureLocation = -1;

        void setTransform(
            const glm::vec2& position,
            const glm::vec2& size,
            float rotation,
            float viewportWidth,
            float viewportHeight
        ) {
            const glm::mat4 projection = glm::ortho(
                0.0f,
                viewportWidth,
                viewportHeight,
                0.0f,
                -1.0f,
                1.0f
            );

            glm::mat4 model(1.0f);

            model = glm::translate(
                model,
                glm::vec3(position, 0.0f)
            );

            model = glm::rotate(
                model,
                rotation,
                glm::vec3(0.0f, 0.0f, 1.0f)
            );

            model = glm::scale(
                model,
                glm::vec3(size, 1.0f)
            );

            glUniformMatrix4fv(
                projectionLocation,
                1,
                GL_FALSE,
                glm::value_ptr(projection)
            );

            glUniformMatrix4fv(
                modelLocation,
                1,
                GL_FALSE,
                glm::value_ptr(model)
            );
        }

        Impl() {
            const float vertices[] = {
                -0.5f, -0.5f,     0.0f, 0.0f,
                 0.5f, -0.5f,     1.0f, 0.0f,
                 0.5f,  0.5f,     1.0f, 1.0f,

                -0.5f, -0.5f,     0.0f, 0.0f,
                 0.5f,  0.5f,     1.0f, 1.0f,
                -0.5f,  0.5f,     0.0f, 1.0f
            };

            shaderProgram = createShaderProgram();

            projectionLocation = glGetUniformLocation(
                shaderProgram, "uProjection"
            );

            modelLocation = glGetUniformLocation(
                shaderProgram, "uModel"
            );

            colorLocation = glGetUniformLocation(
                shaderProgram, "uColor"
            );

            useTextureLocation = glGetUniformLocation(
                shaderProgram, "uUseTexture"
            );

            textureLocation = glGetUniformLocation(
                shaderProgram, "uTexture"
            );

            glGenVertexArrays(1, &vertexArray);
            glGenBuffers(1, &vertexBuffer);

            glBindVertexArray(vertexArray);
            glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);

            glBufferData(
                GL_ARRAY_BUFFER,
                sizeof(vertices),
                vertices,
                GL_DYNAMIC_DRAW
            );

            glVertexAttribPointer(
                0,
                2,
                GL_FLOAT,
                GL_FALSE,
                4 * sizeof(float),
                nullptr
            );

            glEnableVertexAttribArray(0);

            glVertexAttribPointer(
                1,
                2,
                GL_FLOAT,
                GL_FALSE,
                4 * sizeof(float),
                reinterpret_cast<void*>(2 * sizeof(float))
            );

            glEnableVertexAttribArray(1);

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
        const glm::vec4& color,
        float rotation
    ) {
        GLint viewport[4] = {};
        glGetIntegerv(GL_VIEWPORT, viewport);

        if (viewport[2] <= 0 || viewport[3] <= 0) {
            return;
        }

        glUseProgram(m_impl->shaderProgram);

        m_impl->setTransform(
            position,
            size,
            rotation,
            static_cast<float>(viewport[2]),
            static_cast<float>(viewport[3])
        );

        glUniform1i(m_impl->useTextureLocation, GL_FALSE);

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




    void OpenGLRenderer::drawTexture(
        const Texture& texture,
        const glm::vec2& position,
        const glm::vec2& size,
        float rotation
    ) {
        drawTextureRegion(
            texture,
            position,
            size,
            glm::vec2(0.0f, 0.0f),
            glm::vec2(1.0f, 1.0f),
            rotation
        );
    }



    void OpenGLRenderer::drawTextureRegion(
        const Texture& texture,
        const glm::vec2& position,
        const glm::vec2& size,
        const glm::vec2& uvPosition,
        const glm::vec2& uvSize,
        float rotation
    ) {
        const auto* openGLTexture =
            dynamic_cast<const OpenGLTexture*>(&texture);

        if (!openGLTexture) {
            throw std::invalid_argument(
                "Texture is not compatible with OpenGLRenderer."
            );
        }

        GLint viewport[4] = {};
        glGetIntegerv(GL_VIEWPORT, viewport);

        if (viewport[2] <= 0 || viewport[3] <= 0) {
            return;
        }

        const float u0 = uvPosition.x;
        const float v0 = uvPosition.y;
        const float u1 = u0 + uvSize.x;
        const float v1 = v0 + uvSize.y;

        const float vertices[] = {
            -0.5f, -0.5f,    u0, v0,
             0.5f, -0.5f,    u1, v0,
             0.5f,  0.5f,    u1, v1,

            -0.5f, -0.5f,    u0, v0,
             0.5f,  0.5f,    u1, v1,
            -0.5f,  0.5f,    u0, v1
        };

        glBindBuffer(GL_ARRAY_BUFFER, m_impl->vertexBuffer);

        glBufferSubData(
            GL_ARRAY_BUFFER,
            0,
            sizeof(vertices),
            vertices
        );

        glBindBuffer(GL_ARRAY_BUFFER, 0);

        glUseProgram(m_impl->shaderProgram);

        m_impl->setTransform(
            position,
            size,
            rotation,
            static_cast<float>(viewport[2]),
            static_cast<float>(viewport[3])
        );

        glUniform1i(m_impl->useTextureLocation, GL_TRUE);
        glUniform1i(m_impl->textureLocation, 0);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, openGLTexture->getTextureId());

        glBindVertexArray(m_impl->vertexArray);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        glBindVertexArray(0);
        glBindTexture(GL_TEXTURE_2D, 0);
    }


    glm::vec2 OpenGLRenderer::getViewportSize() const {
        GLint viewport[4] = {};

        glGetIntegerv(GL_VIEWPORT, viewport);

        return glm::vec2(
            static_cast<float>(viewport[2]),
            static_cast<float>(viewport[3])
        );
    }

    std::unique_ptr<Texture> OpenGLRenderer::createTexture(
        const std::string& filePath
    ) {
        return std::make_unique<OpenGLTexture>(filePath);
    }

}

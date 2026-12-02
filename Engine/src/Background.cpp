#include "engine/Background.h"

#include <algorithm>
#include <random>

namespace engine {

    Background::Background(float width, float height)
        : m_width(width),
        m_height(height) {

        std::mt19937 generator(2000);

        generateStars(
            m_farStars,
            100,
            1.0f,
            2.0f,
            20.0f,
            generator
        );

        generateStars(
            m_nearStars,
            45,
            2.0f,
            3.5f,
            65.0f,
            generator
        );
    }

    void Background::generateStars(
        std::vector<Star>& stars,
        int count,
        float minSize,
        float maxSize,
        float speed,
        std::mt19937& generator
    ) {
        std::uniform_real_distribution<float> xDistribution(
            0.0f, m_width
        );

        std::uniform_real_distribution<float> yDistribution(
            0.0f, m_height
        );

        std::uniform_real_distribution<float> sizeDistribution(
            minSize, maxSize
        );

        std::uniform_real_distribution<float> brightnessDistribution(
            0.35f, 1.0f
        );

        for (int i = 0; i < count; ++i) {
            Star star;

            star.position = glm::vec2(
                xDistribution(generator),
                yDistribution(generator)
            );

            star.size = sizeDistribution(generator);
            star.speed = speed;
            star.brightness = brightnessDistribution(generator);

            stars.push_back(star);
        }
    }

    void Background::update(float deltaTime) {
        updateLayer(m_farStars, deltaTime);
        updateLayer(m_nearStars, deltaTime);
    }

    void Background::updateLayer(
        std::vector<Star>& stars,
        float deltaTime
    ) {
        for (Star& star : stars) {
            star.position.y += star.speed * deltaTime;

            if (star.position.y > m_height) {
                star.position.y = -star.size;
            }
        }
    }

    void Background::render(Renderer& renderer) {
        renderLayer(renderer, m_farStars);
        renderLayer(renderer, m_nearStars);
    }

    void Background::renderLayer(
        Renderer& renderer,
        const std::vector<Star>& stars
    ) {
        for (const Star& star : stars) {
            const glm::vec4 color(
                star.brightness,
                star.brightness,
                star.brightness,
                1.0f
            );

            renderer.drawRectangle(
                star.position,
                glm::vec2(star.size),
                color
            );
        }
    }

    void Background::resize(float width, float height) {
        if (width <= 0.0f || height <= 0.0f) {
            return;
        }

        if (width == m_width && height == m_height) {
            return;
        }

        const float scaleX = width / m_width;
        const float scaleY = height / m_height;

        for (Star& star : m_farStars) {
            star.position.x *= scaleX;
            star.position.y *= scaleY;
        }

        for (Star& star : m_nearStars) {
            star.position.x *= scaleX;
            star.position.y *= scaleY;
        }

        m_width = width;
        m_height = height;
    }

}
#pragma once

#include "engine/Renderer.h"
#include <glm/vec2.hpp>
#include <vector>
#include <random>

namespace engine {

    class Background {
    public:
        Background(float width, float height);

        void update(float deltaTime);
        void resize(float width, float height);
        void render(Renderer& renderer);

    private:
        struct Star {
            glm::vec2 position;
            float size;
            float speed;
            float brightness;
        };

        void generateStars(
            std::vector<Star>& stars,
            int count,
            float minSize,
            float maxSize,
            float speed,
            std::mt19937& generator
        );

        void updateLayer(
            std::vector<Star>& stars,
            float deltaTime
        );

        void renderLayer(
            Renderer& renderer,
            const std::vector<Star>& stars
        );

        float m_width;
        float m_height;

        std::vector<Star> m_farStars;
        std::vector<Star> m_nearStars;
    };

}
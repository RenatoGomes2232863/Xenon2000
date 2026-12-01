#pragma once

namespace engine {

    class Texture {
    public:
        virtual ~Texture() = default;

        virtual int getWidth() const noexcept = 0;
        virtual int getHeight() const noexcept = 0;
    };

}

add_library(Engine STATIC
    src/Application.cpp
    src/Input.cpp
    src/OpenGLRenderer.cpp
    src/OpenGLTexture.cpp
    src/ResourceManager.cpp
    src/Background.cpp
    src/PhysicsWorld.cpp
)

target_include_directories(Engine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(Engine PUBLIC cxx_std_17)

target_link_libraries(Engine
    PRIVATE
        SDL3::SDL3
        glad::glad
        glm::glm
        box2d::box2d
        OpenGL::GL
)
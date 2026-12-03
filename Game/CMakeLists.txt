add_executable(Xenon2000
    src/main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Projectile.cpp
    src/Enemy.cpp
    src/Explosion.cpp
    src/Loner.cpp
    src/EnemyProjectile.cpp
)

target_include_directories(Xenon2000
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(Xenon2000
    PRIVATE
        Engine
        glm::glm
)

target_compile_features(Xenon2000 PRIVATE cxx_std_17)
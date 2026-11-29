
add_executable(Xenon2000
    src/main.cpp
)

target_link_libraries(Xenon2000
    PRIVATE
        Engine
)

target_compile_features(Xenon2000 PRIVATE cxx_std_17)

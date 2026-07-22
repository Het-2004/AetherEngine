add_library(AetherEngine STATIC
    src/Engine.cpp
    src/Core/Application.cpp
)

target_include_directories(AetherEngine
    PUBLIC
        include
)
add_library(AetherEngine STATIC
    src/Engine.cpp
)

target_include_directories(AetherEngine
    PUBLIC
        include
)
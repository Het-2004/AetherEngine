add_library(AetherEngine STATIC
    src/Engine.cpp
    src/Core/Application.cpp
    src/Window/Window.cpp
    src/Renderer/Renderer.cpp
    src/Renderer/OpenGLContext.cpp
    src/Input/Input.cpp
)

target_include_directories(AetherEngine
    PUBLIC
        include
)

target_link_libraries(AetherEngine
    PUBLIC
        glfw
        glad
)


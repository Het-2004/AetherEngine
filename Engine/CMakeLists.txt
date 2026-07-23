add_library(AetherEngine STATIC
    src/Engine.cpp
    src/Core/Application.cpp
    src/Core/Time.cpp
    src/Core/Log.cpp
    src/Window/Window.cpp
    src/Renderer/Renderer.cpp
    src/Renderer/OpenGLContext.cpp
    src/Input/Input.cpp
    src/Renderer/Shader.cpp


 "include/Aether/Renderer/ShaderLibrary.h" "src/Renderer/ShaderLibrary.cpp")

target_include_directories(AetherEngine
    PUBLIC
        include
)

target_link_libraries(AetherEngine
    PUBLIC
        glfw
        glad
)

target_sources(AetherEngine
    PRIVATE
        src/Core/Application.cpp
        src/Core/Log.cpp
        src/Renderer/Renderer.cpp
        src/Renderer/Shader.cpp
)
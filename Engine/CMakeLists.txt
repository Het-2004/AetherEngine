add_library(AetherEngine STATIC)

target_sources(AetherEngine
    PRIVATE
        # =========================
        # Engine
        # =========================
        src/Engine.cpp

        # =========================
        # Core
        # =========================
        src/Core/Application.cpp
        src/Core/AssetManager.cpp
        src/Core/FileSystem.cpp
        src/Core/Log.cpp
        src/Core/Time.cpp

        # =========================
        # Window
        # =========================
        src/Window/Window.cpp

        # =========================
        # Input
        # =========================
        src/Input/Input.cpp

        # =========================
        # Renderer
        # =========================
        src/Renderer/Renderer.cpp
        src/Renderer/Shader.cpp
        src/Renderer/ShaderLibrary.cpp
        src/Renderer/GraphicsContext.cpp
        src/Renderer/OpenGLContext.cpp
        src/Renderer/Texture.cpp
        src/Renderer/VertexBuffer.cpp
        src/Renderer/IndexBuffer.cpp
        "src/Renderer/VertexArray.cpp"
        src/Renderer/Camera.cpp

        # =========================
        # Third Party
        # =========================
        ../ThirdParty/stb/stb_image.cpp
 "include/Aether/Renderer/BufferLayout.h" "include/Aether/Renderer/OpenGLShader.h" "src/Renderer/OpenGLShader.cpp")

target_include_directories(AetherEngine
    PUBLIC
        include
        ../ThirdParty/glad/include
        ../ThirdParty/glfw/include
        ../ThirdParty/stb
)

target_link_libraries(AetherEngine
    PUBLIC
        glad
        glfw
)
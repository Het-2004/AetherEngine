#include "Aether/Renderer/Renderer.h"

#include <glad/glad.h>

#include "Aether/Core/AssetManager.h"
#include "Aether/Core/Log.h"

namespace Aether
{
    unsigned int Renderer::s_VAO = 0;
    unsigned int Renderer::s_VBO = 0;

    std::shared_ptr<Shader> Renderer::s_Shader = nullptr;

    static const float TriangleVertices[] =
    {
         0.0f,  0.5f, 0.0f,
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f
    };

    void Renderer::CreateTriangle()
    {
        glGenVertexArrays(1, &s_VAO);
        glGenBuffers(1, &s_VBO);

        glBindVertexArray(s_VAO);

        glBindBuffer(GL_ARRAY_BUFFER, s_VBO);
        glBufferData(GL_ARRAY_BUFFER,
            sizeof(TriangleVertices),
            TriangleVertices,
            GL_STATIC_DRAW);

        glVertexAttribPointer(
            0,
            3,
            GL_FLOAT,
            GL_FALSE,
            3 * sizeof(float),
            (void*)0);

        glEnableVertexAttribArray(0);

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }

    bool Renderer::Init()
    {
        CreateTriangle();

        s_Shader = AssetManager::GetShader("Basic");

        if (!s_Shader)
        {
            AE_ERROR("Failed to get shader from AssetManager.");
            return false;
        }

        AE_INFO("Renderer Initialized");

        return true;
    }

    void Renderer::BeginFrame()
    {
        glClear(GL_COLOR_BUFFER_BIT);

        s_Shader->Bind();

        glBindVertexArray(s_VAO);

        glDrawArrays(GL_TRIANGLES, 0, 3);

        glBindVertexArray(0);

        s_Shader->Unbind();
    }

    void Renderer::EndFrame()
    {
    }

    void Renderer::Shutdown()
    {
        AssetManager::Shutdown();

        glDeleteBuffers(1, &s_VBO);
        glDeleteVertexArrays(1, &s_VAO);

        s_VAO = 0;
        s_VBO = 0;

        AE_INFO("Renderer Shutdown");
    }
}
#include "Aether/Renderer/Renderer.h"

#include <glad/glad.h>

#include "Aether/Core/Log.h"
#include "Aether/Renderer/Shader.h"

namespace Aether
{
    unsigned int Renderer::s_VAO = 0;
    unsigned int Renderer::s_VBO = 0;

    std::unique_ptr<Shader> Renderer::s_Shader = nullptr;

    static const float TriangleVertices[] =
    {
         0.0f,  0.5f, 0.0f,
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f
    };

    bool Renderer::Init()
    {
        CreateTriangle();

        s_Shader = std::make_unique<Shader>();

        if (!s_Shader->LoadFromFiles(
            "Assets/Shaders/Basic.vert",
            "Assets/Shaders/Basic.frag"))
        {
            AE_ERROR("Failed to load shader.");
            return false;
        }

        AE_INFO("Renderer initialized.");

        return true;
    }

    void Renderer::CreateTriangle()
    {
        glGenVertexArrays(1, &s_VAO);
        glGenBuffers(1, &s_VBO);

        glBindVertexArray(s_VAO);

        glBindBuffer(GL_ARRAY_BUFFER, s_VBO);
        glBufferData(
            GL_ARRAY_BUFFER,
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

    void Renderer::BeginFrame()
    {
        glClearColor(0.15f, 0.15f, 0.35f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        if (s_Shader)
        {
            s_Shader->Bind();
        }

        glBindVertexArray(s_VAO);

        glDrawArrays(GL_TRIANGLES, 0, 3);

        glBindVertexArray(0);

        if (s_Shader)
        {
            s_Shader->Unbind();
        }
    }

    void Renderer::EndFrame()
    {
        // Window swaps buffers.
    }

    void Renderer::Shutdown()
    {
        s_Shader.reset();

        if (s_VBO != 0)
        {
            glDeleteBuffers(1, &s_VBO);
            s_VBO = 0;
        }

        if (s_VAO != 0)
        {
            glDeleteVertexArrays(1, &s_VAO);
            s_VAO = 0;
        }

        AE_INFO("Renderer shutdown.");
    }
}
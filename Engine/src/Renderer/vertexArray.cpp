#include "Aether/Renderer/VertexArray.h"

#include <glad/glad.h>

namespace Aether
{
    static unsigned int GetComponentCount(ShaderDataType type)
    {
        switch (type)
        {
        case ShaderDataType::Float:  return 1;
        case ShaderDataType::Float2: return 2;
        case ShaderDataType::Float3: return 3;
        case ShaderDataType::Float4: return 4;

        case ShaderDataType::Int:  return 1;
        case ShaderDataType::Int2: return 2;
        case ShaderDataType::Int3: return 3;
        case ShaderDataType::Int4: return 4;

        default:
            return 0;
        }
    }

    VertexArray::VertexArray()
        : m_RendererID(0)
    {
        glGenVertexArrays(1, &m_RendererID);
    }

    VertexArray::~VertexArray()
    {
        if (m_RendererID != 0)
            glDeleteVertexArrays(1, &m_RendererID);
    }

    void VertexArray::Bind() const
    {
        glBindVertexArray(m_RendererID);
    }

    void VertexArray::Unbind() const
    {
        glBindVertexArray(0);
    }

    void VertexArray::AddVertexBuffer(const VertexBuffer& vertexBuffer)
    {
        Bind();
        vertexBuffer.Bind();

        const auto& layout = vertexBuffer.GetLayout();

        unsigned int index = 0;

        for (const auto& element : layout.GetElements())
        {
            glEnableVertexAttribArray(index);

            glVertexAttribPointer(
                index,
                GetComponentCount(element.Type),
                GL_FLOAT,
                element.Normalized ? GL_TRUE : GL_FALSE,
                layout.GetStride(),
                (const void*)(uintptr_t)element.Offset);

            index++;
        }
    }
}
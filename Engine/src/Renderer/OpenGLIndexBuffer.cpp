#include "Aether/Renderer/OpenGLIndexBuffer.h"

#include "Aether/Core/Log.h"

#include <glad/glad.h>

namespace Aether
{

    OpenGLIndexBuffer::OpenGLIndexBuffer(
        const uint32_t* indices,
        uint32_t count)
        : m_Count(count)
    {
        glCreateBuffers(1, &m_RendererID);

        glNamedBufferData(
            m_RendererID,
            count * sizeof(uint32_t),
            indices,
            GL_STATIC_DRAW);

        AE_CORE_TRACE(
            "Created IndexBuffer ({}) Count={}",
            m_RendererID,
            m_Count);
    }

    OpenGLIndexBuffer::~OpenGLIndexBuffer()
    {
        if (m_RendererID)
        {
            glDeleteBuffers(1, &m_RendererID);

            AE_CORE_TRACE(
                "Destroyed IndexBuffer ({})",
                m_RendererID);
        }
    }

    void OpenGLIndexBuffer::Bind() const
    {
        glBindBuffer(
            GL_ELEMENT_ARRAY_BUFFER,
            m_RendererID);
    }

    void OpenGLIndexBuffer::Unbind() const
    {
        glBindBuffer(
            GL_ELEMENT_ARRAY_BUFFER,
            0);
    }

    uint32_t OpenGLIndexBuffer::GetCount() const
    {
        return m_Count;
    }

}
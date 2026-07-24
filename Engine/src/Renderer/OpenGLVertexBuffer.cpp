#include "Aether/Renderer/OpenGLVertexBuffer.h"

#include "Aether/Core/Log.h"

#include <glad/glad.h>

namespace Aether
{

    //------------------------------------------------------------
    // Static Vertex Buffer
    //------------------------------------------------------------

    OpenGLVertexBuffer::OpenGLVertexBuffer(
        const void* vertices,
        uint32_t size)
    {
        glCreateBuffers(1, &m_RendererID);

        glNamedBufferData(
            m_RendererID,
            size,
            vertices,
            GL_STATIC_DRAW);

        AE_CORE_TRACE(
            "Created VertexBuffer ({})",
            m_RendererID);
    }

    //------------------------------------------------------------
    // Dynamic Vertex Buffer
    //------------------------------------------------------------

    OpenGLVertexBuffer::OpenGLVertexBuffer(
        uint32_t size)
    {
        glCreateBuffers(1, &m_RendererID);

        glNamedBufferData(
            m_RendererID,
            size,
            nullptr,
            GL_DYNAMIC_DRAW);

        AE_CORE_TRACE(
            "Created Dynamic VertexBuffer ({})",
            m_RendererID);
    }

    //------------------------------------------------------------

    OpenGLVertexBuffer::~OpenGLVertexBuffer()
    {
        if (m_RendererID)
        {
            glDeleteBuffers(1, &m_RendererID);

            AE_CORE_TRACE(
                "Destroyed VertexBuffer ({})",
                m_RendererID);
        }
    }

    //------------------------------------------------------------

    void OpenGLVertexBuffer::Bind() const
    {
        glBindBuffer(
            GL_ARRAY_BUFFER,
            m_RendererID);
    }

    //------------------------------------------------------------

    void OpenGLVertexBuffer::Unbind() const
    {
        glBindBuffer(
            GL_ARRAY_BUFFER,
            0);
    }

    //------------------------------------------------------------

    void OpenGLVertexBuffer::SetData(
        const void* data,
        uint32_t size)
    {
        glNamedBufferSubData(
            m_RendererID,
            0,
            size,
            data);
    }

    //------------------------------------------------------------

    const BufferLayout&
        OpenGLVertexBuffer::GetLayout() const
    {
        return m_Layout;
    }

    //------------------------------------------------------------

    void OpenGLVertexBuffer::SetLayout(
        const BufferLayout& layout)
    {
        m_Layout = layout;
    }

}
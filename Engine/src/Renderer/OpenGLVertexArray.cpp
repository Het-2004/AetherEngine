#include "Aether/Renderer/OpenGLVertexArray.h"

#include "Aether/Renderer/OpenGLVertexBuffer.h"
#include "Aether/Renderer/OpenGLIndexBuffer.h"
#include "Aether/Renderer/BufferLayout.h"

#include "Aether/Core/Log.h"

#include <glad/glad.h>

namespace Aether
{

    namespace
    {
        static GLenum ShaderDataTypeToOpenGLBaseType(ShaderDataType type)
        {
            switch (type)
            {
            case ShaderDataType::Float:
            case ShaderDataType::Float2:
            case ShaderDataType::Float3:
            case ShaderDataType::Float4:
            case ShaderDataType::Mat3:
            case ShaderDataType::Mat4:
                return GL_FLOAT;

            case ShaderDataType::Int:
                return GL_INT;

            case ShaderDataType::Bool:
                return GL_BOOL;
            }

            AE_CORE_ERROR("Unknown ShaderDataType!");
            return GL_FLOAT;
        }
    }

    OpenGLVertexArray::OpenGLVertexArray()
    {
        glCreateVertexArrays(1, &m_RendererID);

        AE_CORE_TRACE("Created VertexArray ({})", m_RendererID);
    }

    OpenGLVertexArray::~OpenGLVertexArray()
    {
        glDeleteVertexArrays(1, &m_RendererID);

        AE_CORE_TRACE("Destroyed VertexArray ({})", m_RendererID);
    }

    void OpenGLVertexArray::Bind() const
    {
        glBindVertexArray(m_RendererID);
    }

    void OpenGLVertexArray::Unbind() const
    {
        glBindVertexArray(0);
    }

    void OpenGLVertexArray::AddVertexBuffer(
        const std::shared_ptr<VertexBuffer>& vertexBuffer)
    {
        const BufferLayout& layout = vertexBuffer->GetLayout();

        if (layout.GetElements().empty())
        {
            AE_CORE_ERROR("VertexBuffer has no BufferLayout.");
            return;
        }

        auto glVertexBuffer =
            std::dynamic_pointer_cast<OpenGLVertexBuffer>(vertexBuffer);

        if (!glVertexBuffer)
        {
            AE_CORE_ERROR("Invalid VertexBuffer implementation.");
            return;
        }

        uint32_t bindingIndex =
            static_cast<uint32_t>(m_VertexBuffers.size());

        glVertexArrayVertexBuffer(
            m_RendererID,
            bindingIndex,
            glVertexBuffer->GetRendererID(),
            0,
            layout.GetStride());

        for (const auto& element : layout)
        {
            glEnableVertexArrayAttrib(
                m_RendererID,
                m_VertexBufferIndex);

            glVertexArrayAttribFormat(
                m_RendererID,
                m_VertexBufferIndex,
                element.GetComponentCount(),
                ShaderDataTypeToOpenGLBaseType(element.Type),
                element.Normalized ? GL_TRUE : GL_FALSE,
                element.Offset);

            glVertexArrayAttribBinding(
                m_RendererID,
                m_VertexBufferIndex,
                bindingIndex);

            m_VertexBufferIndex++;
        }

        m_VertexBuffers.push_back(vertexBuffer);
    }

    void OpenGLVertexArray::SetIndexBuffer(
        const std::shared_ptr<IndexBuffer>& indexBuffer)
    {
        auto glIndexBuffer =
            std::dynamic_pointer_cast<OpenGLIndexBuffer>(indexBuffer);

        if (!glIndexBuffer)
        {
            AE_CORE_ERROR("Invalid IndexBuffer implementation.");
            return;
        }

        glVertexArrayElementBuffer(
            m_RendererID,
            glIndexBuffer->GetRendererID());

        m_IndexBuffer = indexBuffer;
    }

}
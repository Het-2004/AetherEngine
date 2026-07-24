#pragma once

#include "Aether/Renderer/VertexBuffer.h"

#include <glad/glad.h>

namespace Aether
{
    class OpenGLVertexBuffer : public VertexBuffer
    {
    public:

        // Static Vertex Buffer
        OpenGLVertexBuffer(
            const void* vertices,
            uint32_t size);

        // Dynamic Vertex Buffer
        OpenGLVertexBuffer(
            uint32_t size);

        ~OpenGLVertexBuffer() override;

        //--------------------------------------------------
        // VertexBuffer Interface
        //--------------------------------------------------

        void Bind() const override;

        void Unbind() const override;

        void SetData(
            const void* data,
            uint32_t size) override;

        const BufferLayout& GetLayout() const override;

        void SetLayout(
            const BufferLayout& layout) override;

    private:

        GLuint m_RendererID = 0;

        BufferLayout m_Layout;
    };
}
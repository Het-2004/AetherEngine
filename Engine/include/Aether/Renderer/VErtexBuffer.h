#pragma once

#include "Aether/Renderer/BufferLayout.h"

namespace Aether
{
    class VertexBuffer
    {
    public:
        VertexBuffer(const void* vertices, unsigned int size);
        ~VertexBuffer();

        VertexBuffer(const VertexBuffer&) = delete;
        VertexBuffer& operator=(const VertexBuffer&) = delete;

        void Bind() const;
        void Unbind() const;

        void SetLayout(const BufferLayout& layout)
        {
            m_Layout = layout;
        }

        const BufferLayout& GetLayout() const
        {
            return m_Layout;
        }

        unsigned int GetRendererID() const
        {
            return m_RendererID;
        }

    private:
        unsigned int m_RendererID;
        BufferLayout m_Layout;
    };
}
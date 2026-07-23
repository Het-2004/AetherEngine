#pragma once

namespace Aether
{
    class IndexBuffer
    {
    public:
        IndexBuffer(const unsigned int* indices,
            unsigned int count);

        ~IndexBuffer();

        IndexBuffer(const IndexBuffer&) = delete;
        IndexBuffer& operator=(const IndexBuffer&) = delete;

        void Bind() const;
        void Unbind() const;

        unsigned int GetCount() const
        {
            return m_Count;
        }

        unsigned int GetRendererID() const
        {
            return m_RendererID;
        }

    private:
        unsigned int m_RendererID;
        unsigned int m_Count;
    };
}
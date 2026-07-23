#pragma once

#include "Aether/Renderer/VertexBuffer.h"

namespace Aether
{
    class VertexArray
    {
    public:
        VertexArray();
        ~VertexArray();

        VertexArray(const VertexArray&) = delete;
        VertexArray& operator=(const VertexArray&) = delete;

        void Bind() const;
        void Unbind() const;

        void AddVertexBuffer(const VertexBuffer& vertexBuffer);

        unsigned int GetRendererID() const
        {
            return m_RendererID;
        }

    private:
        unsigned int m_RendererID;
    };
}
#pragma once

#include <memory>
#include <vector>

namespace Aether
{
    class VertexBuffer;
    class IndexBuffer;

    class VertexArray
    {
    public:

        virtual ~VertexArray() = default;

        //--------------------------------------------------------
        // Factory
        //--------------------------------------------------------

        static std::shared_ptr<VertexArray> Create();

        //--------------------------------------------------------
        // Bind
        //--------------------------------------------------------

        virtual void Bind() const = 0;

        virtual void Unbind() const = 0;

        //--------------------------------------------------------
        // Buffers
        //--------------------------------------------------------

        virtual void AddVertexBuffer(
            const std::shared_ptr<VertexBuffer>& vertexBuffer) = 0;

        virtual void SetIndexBuffer(
            const std::shared_ptr<IndexBuffer>& indexBuffer) = 0;

        //--------------------------------------------------------
        // Accessors
        //--------------------------------------------------------

        virtual const std::vector<std::shared_ptr<VertexBuffer>>&
            GetVertexBuffers() const = 0;

        virtual const std::shared_ptr<IndexBuffer>&
            GetIndexBuffer() const = 0;
    };
}
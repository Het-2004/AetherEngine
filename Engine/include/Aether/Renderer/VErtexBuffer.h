#pragma once

#include <cstdint>
#include <memory>

#include "Aether/Renderer/BufferLayout.h"

namespace Aether
{
    class VertexBuffer
    {
    public:

        virtual ~VertexBuffer() = default;

        //----------------------------------------------------------
        // Factory
        //----------------------------------------------------------

        // Create a static vertex buffer with initial data.
        static std::shared_ptr<VertexBuffer> Create(
            const void* vertices,
            uint32_t size);

        // Create a dynamic vertex buffer.
        static std::shared_ptr<VertexBuffer> Create(
            uint32_t size);

        //----------------------------------------------------------
        // Bind / Unbind
        //----------------------------------------------------------

        virtual void Bind() const = 0;
        virtual void Unbind() const = 0;

        //----------------------------------------------------------
        // Data
        //----------------------------------------------------------

        virtual void SetData(
            const void* data,
            uint32_t size) = 0;

        //----------------------------------------------------------
        // Layout
        //----------------------------------------------------------

        virtual const BufferLayout& GetLayout() const = 0;
        virtual void SetLayout(
            const BufferLayout& layout) = 0;
    };
}
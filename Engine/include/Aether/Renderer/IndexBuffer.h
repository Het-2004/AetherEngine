#pragma once

#include <cstdint>
#include <memory>

namespace Aether
{
    class IndexBuffer
    {
    public:

        virtual ~IndexBuffer() = default;

        //--------------------------------------------------------
        // Factory
        //--------------------------------------------------------

        static std::shared_ptr<IndexBuffer> Create(
            const uint32_t* indices,
            uint32_t count);

        //--------------------------------------------------------
        // Bind
        //--------------------------------------------------------

        virtual void Bind() const = 0;

        virtual void Unbind() const = 0;

        //--------------------------------------------------------
        // Information
        //--------------------------------------------------------

        virtual uint32_t GetCount() const = 0;
    };
}
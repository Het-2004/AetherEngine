#pragma once

#include "Aether/Renderer/IndexBuffer.h"

#include <cstdint>

namespace Aether
{
    class OpenGLIndexBuffer : public IndexBuffer
    {
    public:

        OpenGLIndexBuffer(
            const uint32_t* indices,
            uint32_t count);

        ~OpenGLIndexBuffer() override;

        //--------------------------------------------------
        // IndexBuffer Interface
        //--------------------------------------------------

        void Bind() const override;

        void Unbind() const override;

        uint32_t GetCount() const override;

    private:

        uint32_t m_RendererID = 0;
        uint32_t m_Count = 0;
    };
}
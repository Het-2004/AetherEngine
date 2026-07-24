#include "Aether/Renderer/IndexBuffer.h"
#include "Aether/Renderer/OpenGLIndexBuffer.h"

namespace Aether
{

    std::shared_ptr<IndexBuffer> IndexBuffer::Create(
        const uint32_t* indices,
        uint32_t count)
    {
        return std::make_shared<OpenGLIndexBuffer>(
            indices,
            count);
    }

}
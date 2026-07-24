#include "Aether/Renderer/VertexBuffer.h"

#include "Aether/Renderer/OpenGLVertexBuffer.h"

namespace Aether
{

    std::shared_ptr<VertexBuffer> VertexBuffer::Create(
        const void* vertices,
        uint32_t size)
    {
        return std::make_shared<OpenGLVertexBuffer>(
            vertices,
            size);
    }

    std::shared_ptr<VertexBuffer> VertexBuffer::Create(
        uint32_t size)
    {
        return std::make_shared<OpenGLVertexBuffer>(
            size);
    }

}
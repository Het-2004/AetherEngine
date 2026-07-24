#include "Aether/Renderer/VertexArray.h"

#include "Aether/Renderer/OpenGLVertexArray.h"

namespace Aether
{

    std::shared_ptr<VertexArray> VertexArray::Create()
    {
        return std::make_shared<OpenGLVertexArray>();
    }

}
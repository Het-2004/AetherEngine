#include "Aether/Renderer/Texture.h"
#include "Aether/Renderer/OpenGLTexture.h"

namespace Aether
{

    std::shared_ptr<Texture> Texture::Create(
        const std::string& filepath)
    {
        return std::make_shared<OpenGLTexture>(filepath);
    }

}
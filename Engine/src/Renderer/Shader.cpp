#include "Aether/Renderer/Shader.h"
#include "Aether/Renderer/OpenGLShader.h"

namespace Aether
{

    std::shared_ptr<Shader> Shader::Create(
        const std::string& filepath)
    {
        return std::make_shared<OpenGLShader>(filepath);
    }

    std::shared_ptr<Shader> Shader::Create(
        const std::string& name,
        const std::string& vertexSource,
        const std::string& fragmentSource)
    {
        return std::make_shared<OpenGLShader>(
            name,
            vertexSource,
            fragmentSource);
    }

}
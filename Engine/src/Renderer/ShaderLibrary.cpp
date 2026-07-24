#include "Aether/Renderer/ShaderLibrary.h"

#include "Aether/Core/Log.h"

namespace Aether
{

    void ShaderLibrary::Add(const std::shared_ptr<Shader>& shader)
    {
        Add(shader->GetName(), shader);
    }

    void ShaderLibrary::Add(
        const std::string& name,
        const std::shared_ptr<Shader>& shader)
    {
        if (Exists(name))
        {
            AE_CORE_WARN("Shader '{}' already exists.", name);
            return;
        }

        m_Shaders[name] = shader;
    }

    std::shared_ptr<Shader> ShaderLibrary::Load(
        const std::string& filepath)
    {
        auto shader = Shader::Create(filepath);
        Add(shader);
        return shader;
    }

    std::shared_ptr<Shader> ShaderLibrary::Load(
        const std::string& name,
        const std::string& filepath)
    {
        auto shader = Shader::Create(filepath);
        Add(name, shader);
        return shader;
    }

    std::shared_ptr<Shader> ShaderLibrary::Get(
        const std::string& name)
    {
        auto it = m_Shaders.find(name);

        if (it == m_Shaders.end())
        {
            AE_CORE_ERROR("Shader '{}' not found.", name);
            return nullptr;
        }

        return it->second;
    }

    bool ShaderLibrary::Exists(
        const std::string& name) const
    {
        return m_Shaders.find(name) != m_Shaders.end();
    }

}
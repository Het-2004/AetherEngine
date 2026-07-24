#include "Aether/Core/AssetManager.h"

#include "Aether/Core/Log.h"
#include "Aether/Renderer/Shader.h"
#include "Aether/Renderer/Texture.h"

namespace Aether
{
    AssetManager* AssetManager::s_Instance = nullptr;

    AssetManager& AssetManager::Get()
    {
        if (!s_Instance)
            s_Instance = new AssetManager();

        return *s_Instance;
    }

    void AssetManager::Initialize()
    {
        AE_CORE_INFO("AssetManager initialized.");
    }

    void AssetManager::Shutdown()
    {
        Clear();

        delete s_Instance;
        s_Instance = nullptr;

        AE_CORE_INFO("AssetManager shutdown.");
    }

    //--------------------------------------------------------
    // Shader
    //--------------------------------------------------------

    bool AssetManager::LoadShader(
        const std::string& name,
        const std::string& vertexPath,
        const std::string& fragmentPath)
    {
        if (HasShader(name))
        {
            AE_CORE_WARN("Shader '{}' already loaded.", name);
            return true;
        }

        auto shader = std::make_shared<Shader>(vertexPath, fragmentPath);

        m_Shaders[name] = shader;

        AE_CORE_INFO("Loaded Shader '{}'", name);

        return true;
    }

    std::shared_ptr<Shader> AssetManager::GetShader(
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

    bool AssetManager::HasShader(
        const std::string& name) const
    {
        return m_Shaders.find(name) != m_Shaders.end();
    }

    void AssetManager::RemoveShader(
        const std::string& name)
    {
        auto it = m_Shaders.find(name);

        if (it != m_Shaders.end())
        {
            m_Shaders.erase(it);

            AE_CORE_INFO("Removed Shader '{}'", name);
        }
    }

    //--------------------------------------------------------
    // Texture
    //--------------------------------------------------------

    bool AssetManager::LoadTexture(
        const std::string& name,
        const std::string& path)
    {
        if (HasTexture(name))
        {
            AE_CORE_WARN("Texture '{}' already loaded.", name);
            return true;
        }

        auto texture = std::make_shared<Texture>(path);

        m_Textures[name] = texture;

        AE_CORE_INFO("Loaded Texture '{}'", name);

        return true;
    }

    std::shared_ptr<Texture> AssetManager::GetTexture(
        const std::string& name)
    {
        auto it = m_Textures.find(name);

        if (it == m_Textures.end())
        {
            AE_CORE_ERROR("Texture '{}' not found.", name);
            return nullptr;
        }

        return it->second;
    }

    bool AssetManager::HasTexture(
        const std::string& name) const
    {
        return m_Textures.find(name) != m_Textures.end();
    }

    void AssetManager::RemoveTexture(
        const std::string& name)
    {
        auto it = m_Textures.find(name);

        if (it != m_Textures.end())
        {
            m_Textures.erase(it);

            AE_CORE_INFO("Removed Texture '{}'", name);
        }
    }

    //--------------------------------------------------------
    // General
    //--------------------------------------------------------

    void AssetManager::Clear()
    {
        m_Shaders.clear();
        m_Textures.clear();

        AE_CORE_INFO("All assets unloaded.");
    }
}
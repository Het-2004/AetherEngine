#pragma once

#include <memory>
#include <string>
#include <unordered_map>

namespace Aether
{
    class Shader;
    class Texture;

    class AssetManager
    {
    public:

        // Singleton access
        static AssetManager& Get();

        // Initialize / Shutdown
        void Initialize();
        void Shutdown();

        //--------------------------------------------------------
        // Shaders
        //--------------------------------------------------------

        bool LoadShader(
            const std::string& name,
            const std::string& vertexPath,
            const std::string& fragmentPath);

        std::shared_ptr<Shader> GetShader(
            const std::string& name);

        bool HasShader(
            const std::string& name) const;

        void RemoveShader(
            const std::string& name);

        //--------------------------------------------------------
        // Textures
        //--------------------------------------------------------

        bool LoadTexture(
            const std::string& name,
            const std::string& path);

        std::shared_ptr<Texture> GetTexture(
            const std::string& name);

        bool HasTexture(
            const std::string& name) const;

        void RemoveTexture(
            const std::string& name);

        //--------------------------------------------------------
        // General
        //--------------------------------------------------------

        void Clear();

    private:

        AssetManager() = default;
        ~AssetManager() = default;

        AssetManager(const AssetManager&) = delete;
        AssetManager& operator=(const AssetManager&) = delete;

    private:

        static AssetManager* s_Instance;

        std::unordered_map<
            std::string,
            std::shared_ptr<Shader>> m_Shaders;

        std::unordered_map<
            std::string,
            std::shared_ptr<Texture>> m_Textures;
    };
}
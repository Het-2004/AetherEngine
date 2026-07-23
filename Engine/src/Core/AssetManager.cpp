#pragma once

#include <memory>
#include <string>
#include <unordered_map>

#include "Aether/Renderer/Shader.h"

namespace Aether
{
    class AssetManager
    {
    public:
        static std::shared_ptr<Shader> LoadShader(const std::string& shaderName);

        static std::shared_ptr<Shader> GetShader(const std::string& shaderName);

        static void Shutdown();

        static std::string GetVertexShader(const std::string& shaderName);
        static std::string GetFragmentShader(const std::string& shaderName);

        static std::string GetTexture(const std::string& textureName);
        static std::string GetModel(const std::string& modelName);
        static std::string GetFont(const std::string& fontName);
        static std::string GetAudio(const std::string& audioName);

    private:
        static std::unordered_map<std::string, std::shared_ptr<Shader>> s_Shaders;
    };
}
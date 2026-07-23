#include "Aether/Core/FileSystem.h"

namespace Aether
{
    std::string FileSystem::GetAssetsPath()
    {
        return "Assets/";
    }

    std::string FileSystem::GetShaderPath(const std::string& fileName)
    {
        return GetAssetsPath() + "Shaders/" + fileName;
    }

    std::string FileSystem::GetTexturePath(const std::string& fileName)
    {
        return GetAssetsPath() + "Textures/" + fileName;
    }

    std::string FileSystem::GetModelPath(const std::string& fileName)
    {
        return GetAssetsPath() + "Models/" + fileName;
    }

    std::string FileSystem::GetFontPath(const std::string& fileName)
    {
        return GetAssetsPath() + "Fonts/" + fileName;
    }

    std::string FileSystem::GetAudioPath(const std::string& fileName)
    {
        return GetAssetsPath() + "Audio/" + fileName;
    }
}
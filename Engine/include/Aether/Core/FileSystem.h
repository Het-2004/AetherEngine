#pragma once

#include <string>

namespace Aether
{
    class FileSystem
    {
    public:
        static std::string GetAssetsPath();

        static std::string GetShaderPath(const std::string& fileName);

        static std::string GetTexturePath(const std::string& fileName);

        static std::string GetModelPath(const std::string& fileName);

        static std::string GetFontPath(const std::string& fileName);

        static std::string GetAudioPath(const std::string& fileName);
    };
}
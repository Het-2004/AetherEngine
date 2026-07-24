#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace Aether
{
    class FileSystem
    {
    public:

        // File Operations
        static bool Exists(const std::filesystem::path& path);
        static bool IsFile(const std::filesystem::path& path);
        static bool IsDirectory(const std::filesystem::path& path);

        static bool CreateDirectory(const std::filesystem::path& path);

        static bool Delete(const std::filesystem::path& path);

        static bool Copy(
            const std::filesystem::path& source,
            const std::filesystem::path& destination);

        static bool Move(
            const std::filesystem::path& source,
            const std::filesystem::path& destination);

        //--------------------------------------------------------
        // Reading / Writing
        //--------------------------------------------------------

        static std::string ReadTextFile(
            const std::filesystem::path& path);

        static bool WriteTextFile(
            const std::filesystem::path& path,
            const std::string& text);

        static std::vector<uint8_t> ReadBinaryFile(
            const std::filesystem::path& path);

        static bool WriteBinaryFile(
            const std::filesystem::path& path,
            const std::vector<uint8_t>& data);

        //--------------------------------------------------------
        // Information
        //--------------------------------------------------------

        static std::string GetFilename(
            const std::filesystem::path& path);

        static std::string GetStem(
            const std::filesystem::path& path);

        static std::string GetExtension(
            const std::filesystem::path& path);

        static std::filesystem::path GetParent(
            const std::filesystem::path& path);

        static std::filesystem::path GetCurrentDirectory();

        static void SetCurrentDirectory(
            const std::filesystem::path& path);

        //--------------------------------------------------------
        // Directory
        //--------------------------------------------------------

        static std::vector<std::filesystem::path> ListFiles(
            const std::filesystem::path& directory,
            bool recursive = false);
    };
}
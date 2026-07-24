#include "Aether/Core/FileSystem.h"
#include "Aether/Core/Log.h"

#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

namespace Aether
{

    bool FileSystem::Exists(const fs::path& path)
    {
        return fs::exists(path);
    }

    bool FileSystem::IsFile(const fs::path& path)
    {
        return fs::exists(path) && fs::is_regular_file(path);
    }

    bool FileSystem::IsDirectory(const fs::path& path)
    {
        return fs::exists(path) && fs::is_directory(path);
    }

    bool FileSystem::CreateDirectory(const fs::path& path)
    {
        try
        {
            if (Exists(path))
                return true;

            return fs::create_directories(path);
        }
        catch (const std::exception& e)
        {
            AE_CORE_ERROR("CreateDirectory failed: {}", e.what());
            return false;
        }
    }

    bool FileSystem::Delete(const fs::path& path)
    {
        try
        {
            return fs::remove_all(path) > 0;
        }
        catch (const std::exception& e)
        {
            AE_CORE_ERROR("Delete failed: {}", e.what());
            return false;
        }
    }

    bool FileSystem::Copy(
        const fs::path& source,
        const fs::path& destination)
    {
        try
        {
            fs::copy(
                source,
                destination,
                fs::copy_options::overwrite_existing |
                fs::copy_options::recursive);

            return true;
        }
        catch (const std::exception& e)
        {
            AE_CORE_ERROR("Copy failed: {}", e.what());
            return false;
        }
    }

    bool FileSystem::Move(
        const fs::path& source,
        const fs::path& destination)
    {
        try
        {
            fs::rename(source, destination);
            return true;
        }
        catch (const std::exception& e)
        {
            AE_CORE_ERROR("Move failed: {}", e.what());
            return false;
        }
    }

    std::string FileSystem::ReadTextFile(const fs::path& path)
    {
        std::ifstream file(path, std::ios::in);

        if (!file.is_open())
        {
            AE_CORE_ERROR("Cannot open file: {}", path.string());
            return "";
        }

        std::stringstream ss;
        ss << file.rdbuf();

        return ss.str();
    }

    bool FileSystem::WriteTextFile(
        const fs::path& path,
        const std::string& text)
    {
        std::ofstream file(path, std::ios::out);

        if (!file.is_open())
        {
            AE_CORE_ERROR("Cannot write file: {}", path.string());
            return false;
        }

        file << text;

        return true;
    }

    std::vector<uint8_t> FileSystem::ReadBinaryFile(
        const fs::path& path)
    {
        std::ifstream file(path, std::ios::binary);

        if (!file.is_open())
        {
            AE_CORE_ERROR("Cannot open binary file: {}", path.string());
            return {};
        }

        file.seekg(0, std::ios::end);
        size_t size = static_cast<size_t>(file.tellg());
        file.seekg(0, std::ios::beg);

        std::vector<uint8_t> data(size);

        file.read(reinterpret_cast<char*>(data.data()), size);

        return data;
    }

    bool FileSystem::WriteBinaryFile(
        const fs::path& path,
        const std::vector<uint8_t>& data)
    {
        std::ofstream file(path, std::ios::binary);

        if (!file.is_open())
        {
            AE_CORE_ERROR("Cannot write binary file: {}", path.string());
            return false;
        }

        file.write(
            reinterpret_cast<const char*>(data.data()),
            data.size());

        return true;
    }

    std::string FileSystem::GetFilename(
        const fs::path& path)
    {
        return path.filename().string();
    }

    std::string FileSystem::GetStem(
        const fs::path& path)
    {
        return path.stem().string();
    }

    std::string FileSystem::GetExtension(
        const fs::path& path)
    {
        return path.extension().string();
    }

    fs::path FileSystem::GetParent(
        const fs::path& path)
    {
        return path.parent_path();
    }

    fs::path FileSystem::GetCurrentDirectory()
    {
        return fs::current_path();
    }

    void FileSystem::SetCurrentDirectory(
        const fs::path& path)
    {
        fs::current_path(path);
    }

    std::vector<fs::path> FileSystem::ListFiles(
        const fs::path& directory,
        bool recursive)
    {
        std::vector<fs::path> files;

        if (!Exists(directory))
            return files;

        if (recursive)
        {
            for (const auto& entry :
                fs::recursive_directory_iterator(directory))
            {
                files.push_back(entry.path());
            }
        }
        else
        {
            for (const auto& entry :
                fs::directory_iterator(directory))
            {
                files.push_back(entry.path());
            }
        }

        return files;
    }

}
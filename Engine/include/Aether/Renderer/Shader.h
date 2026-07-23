#pragma once

#include <string>

namespace Aether
{
    class Shader
    {
    public:
        Shader();
        ~Shader();

        // Load shader from source strings
        bool Load(const std::string& vertexSource,
            const std::string& fragmentSource);

        // Load shader from files
        bool LoadFromFiles(const std::string& vertexPath,
            const std::string& fragmentPath);

        void Bind() const;
        void Unbind() const;

        unsigned int GetRendererID() const
        {
            return m_RendererID;
        }

    private:
        unsigned int CompileShader(unsigned int type,
            const std::string& source);

    private:
        unsigned int m_RendererID;
    };
}
#pragma once

#include <string>

namespace Aether
{
    class Shader
    {
    public:
        Shader();
        ~Shader();

        bool Load(
            const std::string& vertexSource,
            const std::string& fragmentSource);

        bool LoadFromFiles(
            const std::string& vertexPath,
            const std::string& fragmentPath);

        void Bind() const;
        void Unbind() const;

        // =====================
        // Uniforms
        // =====================

        void SetInt(
            const std::string& name,
            int value);

        void SetFloat(
            const std::string& name,
            float value);

        void SetVec2(
            const std::string& name,
            float x,
            float y);

        void SetVec3(
            const std::string& name,
            float x,
            float y,
            float z);

        void SetVec4(
            const std::string& name,
            float x,
            float y,
            float z,
            float w);

        unsigned int GetRendererID() const
        {
            return m_RendererID;
        }

    private:
        unsigned int CompileShader(
            unsigned int type,
            const std::string& source);

        int GetUniformLocation(
            const std::string& name);

    private:
        unsigned int m_RendererID;
    };
}
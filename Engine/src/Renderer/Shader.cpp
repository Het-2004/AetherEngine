#include "Aether/Renderer/Shader.h"

#include <fstream>
#include <sstream>
#include <unordered_map>

#include <glad/glad.h>

#include "Aether/Core/Log.h"

namespace Aether
{
    namespace
    {
        std::string ReadFile(const std::string& path)
        {
            std::ifstream file(path);

            if (!file.is_open())
            {
                AE_ERROR("Failed to open shader file.");
                return "";
            }

            std::stringstream stream;
            stream << file.rdbuf();

            return stream.str();
        }

        std::unordered_map<std::string, int> s_UniformCache;
    }

    Shader::Shader()
        : m_RendererID(0)
    {
    }

    Shader::~Shader()
    {
        if (m_RendererID != 0)
        {
            glDeleteProgram(m_RendererID);
        }
    }

    unsigned int Shader::CompileShader(unsigned int type, const std::string& source)
    {
        GLuint shader = glCreateShader(type);

        const char* src = source.c_str();

        glShaderSource(shader, 1, &src, nullptr);
        glCompileShader(shader);

        GLint success = 0;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

        if (!success)
        {
            char infoLog[1024];

            glGetShaderInfoLog(shader,
                sizeof(infoLog),
                nullptr,
                infoLog);

            AE_ERROR(infoLog);

            glDeleteShader(shader);

            return 0;
        }

        return shader;
    }

    bool Shader::Load(const std::string& vertexSource,
        const std::string& fragmentSource)
    {
        GLuint vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSource);

        if (vertexShader == 0)
            return false;

        GLuint fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSource);

        if (fragmentShader == 0)
        {
            glDeleteShader(vertexShader);
            return false;
        }

        m_RendererID = glCreateProgram();

        glAttachShader(m_RendererID, vertexShader);
        glAttachShader(m_RendererID, fragmentShader);

        glLinkProgram(m_RendererID);

        GLint success = 0;
        glGetProgramiv(m_RendererID, GL_LINK_STATUS, &success);

        if (!success)
        {
            char infoLog[1024];

            glGetProgramInfoLog(
                m_RendererID,
                sizeof(infoLog),
                nullptr,
                infoLog);

            AE_ERROR(infoLog);

            glDeleteProgram(m_RendererID);
            m_RendererID = 0;

            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);

            return false;
        }

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        AE_INFO("Shader compiled and linked successfully.");

        return true;
    }

    bool Shader::LoadFromFiles(const std::string& vertexPath,
        const std::string& fragmentPath)
    {
        std::string vertexSource = ReadFile(vertexPath);
        std::string fragmentSource = ReadFile(fragmentPath);

        if (vertexSource.empty())
        {
            AE_ERROR("Vertex shader source is empty.");
            return false;
        }

        if (fragmentSource.empty())
        {
            AE_ERROR("Fragment shader source is empty.");
            return false;
        }

        return Load(vertexSource, fragmentSource);
    }

    void Shader::Bind() const
    {
        glUseProgram(m_RendererID);
    }

    void Shader::Unbind() const
    {
        glUseProgram(0);
    }

    int Shader::GetUniformLocation(const std::string& name)
    {
        auto it = s_UniformCache.find(name);

        if (it != s_UniformCache.end())
            return it->second;

        int location = glGetUniformLocation(
            m_RendererID,
            name.c_str());

        s_UniformCache[name] = location;

        return location;
    }

    void Shader::SetInt(const std::string& name, int value)
    {
        Bind();
        glUniform1i(GetUniformLocation(name), value);
    }

    void Shader::SetFloat(const std::string& name, float value)
    {
        Bind();
        glUniform1f(GetUniformLocation(name), value);
    }

    void Shader::SetVec2(const std::string& name, float x, float y)
    {
        Bind();
        glUniform2f(GetUniformLocation(name), x, y);
    }

    void Shader::SetVec3(const std::string& name,
        float x,
        float y,
        float z)
    {
        Bind();
        glUniform3f(GetUniformLocation(name), x, y, z);
    }

    void Shader::SetVec4(const std::string& name,
        float x,
        float y,
        float z,
        float w)
    {
        Bind();
        glUniform4f(GetUniformLocation(name), x, y, z, w);
    }
}
#include "Aether/Renderer/OpenGLShader.h"

#include "Aether/Core/Log.h"

#include <glad/glad.h>

#include <glm/gtc/type_ptr.hpp>

#include <fstream>
#include <sstream>
#include <vector>
#include <array>

namespace Aether
{

    namespace
    {
        GLenum ShaderTypeFromString(const std::string& type)
        {
            if (type == "vertex")
                return GL_VERTEX_SHADER;

            if (type == "fragment" || type == "pixel")
                return GL_FRAGMENT_SHADER;

            AE_CORE_ERROR("Unknown shader type: {}", type);
            return 0;
        }
    }

    OpenGLShader::OpenGLShader(const std::string& filepath)
        : m_FilePath(filepath)
    {
        std::string source = ReadFile(filepath);
        auto shaderSources = PreProcess(source);
        Compile(shaderSources);

        auto lastSlash = filepath.find_last_of("/\\");
        lastSlash = (lastSlash == std::string::npos) ? 0 : lastSlash + 1;

        auto lastDot = filepath.rfind('.');
        auto count = lastDot == std::string::npos
            ? filepath.size() - lastSlash
            : lastDot - lastSlash;

        m_Name = filepath.substr(lastSlash, count);
    }

    OpenGLShader::OpenGLShader(
        const std::string& name,
        const std::string& vertexSource,
        const std::string& fragmentSource)
        : m_Name(name)
    {
        std::unordered_map<uint32_t, std::string> shaders;
        shaders[GL_VERTEX_SHADER] = vertexSource;
        shaders[GL_FRAGMENT_SHADER] = fragmentSource;

        Compile(shaders);
    }

    OpenGLShader::~OpenGLShader()
    {
        glDeleteProgram(m_RendererID);
    }

    void OpenGLShader::Bind() const
    {
        glUseProgram(m_RendererID);
    }

    void OpenGLShader::Unbind() const
    {
        glUseProgram(0);
    }

    const std::string& OpenGLShader::GetName() const
    {
        return m_Name;
    }

    void OpenGLShader::SetInt(
        const std::string& name,
        int value)
    {
        UploadUniformInt(name, value);
    }

    void OpenGLShader::SetIntArray(
        const std::string& name,
        const int* values,
        uint32_t count)
    {
        UploadUniformIntArray(name, values, count);
    }

    void OpenGLShader::SetFloat(
        const std::string& name,
        float value)
    {
        UploadUniformFloat(name, value);
    }

    void OpenGLShader::SetFloat2(
        const std::string& name,
        const glm::vec2& value)
    {
        UploadUniformFloat2(name, value);
    }

    void OpenGLShader::SetFloat3(
        const std::string& name,
        const glm::vec3& value)
    {
        UploadUniformFloat3(name, value);
    }

    void OpenGLShader::SetFloat4(
        const std::string& name,
        const glm::vec4& value)
    {
        UploadUniformFloat4(name, value);
    }

    void OpenGLShader::SetMat3(
        const std::string& name,
        const glm::mat3& matrix)
    {
        UploadUniformMat3(name, matrix);
    }

    void OpenGLShader::SetMat4(
        const std::string& name,
        const glm::mat4& matrix)
    {
        UploadUniformMat4(name, matrix);
    }

    std::string OpenGLShader::ReadFile(const std::string& filepath)
    {
        std::ifstream file(filepath, std::ios::in | std::ios::binary);

        if (!file)
        {
            AE_CORE_ERROR("Failed to open shader: {}", filepath);
            return {};
        }

        std::stringstream ss;
        ss << file.rdbuf();

        return ss.str();
    }

    std::unordered_map<uint32_t, std::string> OpenGLShader::PreProcess(
        const std::string& source)
    {
        std::unordered_map<uint32_t, std::string> shaderSources;

        const char* token = "#type";
        size_t tokenLength = strlen(token);

        size_t pos = source.find(token);

        while (pos != std::string::npos)
        {
            size_t eol = source.find_first_of("\r\n", pos);
            size_t begin = pos + tokenLength + 1;

            std::string type = source.substr(begin, eol - begin);

            size_t nextLine = source.find_first_not_of("\r\n", eol);

            pos = source.find(token, nextLine);

            shaderSources[ShaderTypeFromString(type)] =
                source.substr(
                    nextLine,
                    pos == std::string::npos
                    ? source.size() - nextLine
                    : pos - nextLine);
        }

        return shaderSources;
    }

    void OpenGLShader::Compile(
        const std::unordered_map<uint32_t, std::string>& shaderSources)
    {
        GLuint program = glCreateProgram();

        std::vector<GLuint> shaderIDs;
        shaderIDs.reserve(shaderSources.size());

        for (const auto& [type, source] : shaderSources)
        {
            GLuint shader = glCreateShader(type);

            const GLchar* src = source.c_str();
            glShaderSource(shader, 1, &src, nullptr);
            glCompileShader(shader);

            GLint compiled = 0;
            glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);

            if (compiled == GL_FALSE)
            {
                GLint length = 0;
                glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);

                std::string infoLog(length, '\0');
                glGetShaderInfoLog(shader, length, &length, infoLog.data());

                glDeleteShader(shader);

                AE_CORE_ERROR("Shader compilation failed:\n{}", infoLog);
                return;
            }

            glAttachShader(program, shader);
            shaderIDs.push_back(shader);
        }

        glLinkProgram(program);

        GLint linked = 0;
        glGetProgramiv(program, GL_LINK_STATUS, &linked);

        if (linked == GL_FALSE)
        {
            GLint length = 0;
            glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);

            std::string infoLog(length, '\0');
            glGetProgramInfoLog(program, length, &length, infoLog.data());

            glDeleteProgram(program);

            for (GLuint shader : shaderIDs)
                glDeleteShader(shader);

            AE_CORE_ERROR("Shader linking failed:\n{}", infoLog);
            return;
        }

        for (GLuint shader : shaderIDs)
        {
            glDetachShader(program, shader);
            glDeleteShader(shader);
        }

        m_RendererID = program;
    }

    int OpenGLShader::GetUniformLocation(const std::string& name)
    {
        auto it = m_UniformLocationCache.find(name);

        if (it != m_UniformLocationCache.end())
            return it->second;

        GLint location = glGetUniformLocation(
            m_RendererID,
            name.c_str());

        if (location == -1)
            AE_CORE_WARN("Uniform '{}' not found.", name);

        m_UniformLocationCache[name] = location;

        return location;
    }

    void OpenGLShader::UploadUniformInt(
        const std::string& name,
        int value)
    {
        glUniform1i(
            GetUniformLocation(name),
            value);
    }

    void OpenGLShader::UploadUniformIntArray(
        const std::string& name,
        const int* values,
        uint32_t count)
    {
        glUniform1iv(
            GetUniformLocation(name),
            static_cast<GLsizei>(count),
            values);
    }

    void OpenGLShader::UploadUniformFloat(
        const std::string& name,
        float value)
    {
        glUniform1f(
            GetUniformLocation(name),
            value);
    }

    void OpenGLShader::UploadUniformFloat2(
        const std::string& name,
        const glm::vec2& value)
    {
        glUniform2fv(
            GetUniformLocation(name),
            1,
            glm::value_ptr(value));
    }

    void OpenGLShader::UploadUniformFloat3(
        const std::string& name,
        const glm::vec3& value)
    {
        glUniform3fv(
            GetUniformLocation(name),
            1,
            glm::value_ptr(value));
    }

    void OpenGLShader::UploadUniformFloat4(
        const std::string& name,
        const glm::vec4& value)
    {
        glUniform4fv(
            GetUniformLocation(name),
            1,
            glm::value_ptr(value));
    }

    void OpenGLShader::UploadUniformMat3(
        const std::string& name,
        const glm::mat3& matrix)
    {
        glUniformMatrix3fv(
            GetUniformLocation(name),
            1,
            GL_FALSE,
            glm::value_ptr(matrix));
    }

    void OpenGLShader::UploadUniformMat4(
        const std::string& name,
        const glm::mat4& matrix)
    {
        glUniformMatrix4fv(
            GetUniformLocation(name),
            1,
            GL_FALSE,
            glm::value_ptr(matrix));
    }

} // namespace Aether
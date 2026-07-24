#pragma once

#include "Aether/Renderer/Shader.h"

#include <glm/glm.hpp>

#include <unordered_map>
#include <string>
#include <cstdint>

namespace Aether
{

    class OpenGLShader : public Shader
    {
    public:
        OpenGLShader(const std::string& filepath);

        OpenGLShader(
            const std::string& name,
            const std::string& vertexSource,
            const std::string& fragmentSource);

        ~OpenGLShader() override;

        void Bind() const override;
        void Unbind() const override;

        const std::string& GetName() const override;

        void SetInt(
            const std::string& name,
            int value) override;

        void SetIntArray(
            const std::string& name,
            const int* values,
            uint32_t count) override;

        void SetFloat(
            const std::string& name,
            float value) override;

        void SetFloat2(
            const std::string& name,
            const glm::vec2& value) override;

        void SetFloat3(
            const std::string& name,
            const glm::vec3& value) override;

        void SetFloat4(
            const std::string& name,
            const glm::vec4& value) override;

        void SetMat3(
            const std::string& name,
            const glm::mat3& matrix) override;

        void SetMat4(
            const std::string& name,
            const glm::mat4& matrix) override;

    private:
        std::string ReadFile(const std::string& filepath);

        std::unordered_map<uint32_t, std::string> PreProcess(
            const std::string& source);

        void Compile(
            const std::unordered_map<uint32_t, std::string>& shaderSources);

        int GetUniformLocation(const std::string& name);

        void UploadUniformInt(
            const std::string& name,
            int value);

        void UploadUniformIntArray(
            const std::string& name,
            const int* values,
            uint32_t count);

        void UploadUniformFloat(
            const std::string& name,
            float value);

        void UploadUniformFloat2(
            const std::string& name,
            const glm::vec2& value);

        void UploadUniformFloat3(
            const std::string& name,
            const glm::vec3& value);

        void UploadUniformFloat4(
            const std::string& name,
            const glm::vec4& value);

        void UploadUniformMat3(
            const std::string& name,
            const glm::mat3& matrix);

        void UploadUniformMat4(
            const std::string& name,
            const glm::mat4& matrix);

    private:
        uint32_t m_RendererID = 0;

        std::string m_FilePath;
        std::string m_Name;

        std::unordered_map<std::string, int> m_UniformLocationCache;
    };

}
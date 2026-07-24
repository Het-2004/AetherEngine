#pragma once

#include <glm/glm.hpp>

#include <memory>
#include <string>

namespace Aether
{

    class Shader
    {
    public:

        virtual ~Shader() = default;

        //------------------------------------------------------------
        // Factory
        //------------------------------------------------------------

        static std::shared_ptr<Shader> Create(
            const std::string& filepath);

        static std::shared_ptr<Shader> Create(
            const std::string& name,
            const std::string& vertexSource,
            const std::string& fragmentSource);

        //------------------------------------------------------------
        // Binding
        //------------------------------------------------------------

        virtual void Bind() const = 0;

        virtual void Unbind() const = 0;

        //------------------------------------------------------------
        // Information
        //------------------------------------------------------------

        virtual const std::string& GetName() const = 0;

        //------------------------------------------------------------
        // Uniforms
        //------------------------------------------------------------

        virtual void SetInt(
            const std::string& name,
            int value) = 0;

        virtual void SetIntArray(
            const std::string& name,
            int* values,
            uint32_t count) = 0;

        virtual void SetFloat(
            const std::string& name,
            float value) = 0;

        virtual void SetFloat2(
            const std::string& name,
            const glm::vec2& value) = 0;

        virtual void SetFloat3(
            const std::string& name,
            const glm::vec3& value) = 0;

        virtual void SetFloat4(
            const std::string& name,
            const glm::vec4& value) = 0;

        virtual void SetMat3(
            const std::string& name,
            const glm::mat3& matrix) = 0;

        virtual void SetMat4(
            const std::string& name,
            const glm::mat4& matrix) = 0;
    };

}
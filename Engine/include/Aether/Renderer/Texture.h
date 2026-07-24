#pragma once

#include <cstdint>
#include <memory>
#include <string>

namespace Aether
{

    class Texture
    {
    public:
        virtual ~Texture() = default;

        static std::shared_ptr<Texture> Create(
            const std::string& filepath);

        virtual uint32_t GetWidth() const = 0;
        virtual uint32_t GetHeight() const = 0;

        virtual uint32_t GetRendererID() const = 0;

        virtual const std::string& GetPath() const = 0;

        virtual void Bind(uint32_t slot = 0) const = 0;

        virtual bool operator==(const Texture& other) const = 0;
    };

}
#pragma once

#include <string>

namespace Aether
{
    class Texture
    {
    public:
        Texture();
        ~Texture();

        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        bool Load(const std::string& filePath);

        void Bind(unsigned int slot = 0) const;
        void Unbind() const;

        unsigned int GetRendererID() const
        {
            return m_RendererID;
        }

        int GetWidth() const
        {
            return m_Width;
        }

        int GetHeight() const
        {
            return m_Height;
        }

        int GetChannels() const
        {
            return m_Channels;
        }

        bool IsLoaded() const
        {
            return m_RendererID != 0;
        }

    private:
        unsigned int m_RendererID;

        int m_Width;
        int m_Height;
        int m_Channels;
    };
}
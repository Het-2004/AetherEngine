#include "Aether/Renderer/Texture.h"

#include <glad/glad.h>
#include <stb_image.h>

#include "Aether/Core/Log.h"

namespace Aether
{
    Texture::Texture()
        : m_RendererID(0),
        m_Width(0),
        m_Height(0),
        m_Channels(0)
    {
    }

    Texture::~Texture()
    {
        if (m_RendererID != 0)
        {
            glDeleteTextures(1, &m_RendererID);
        }
    }

    bool Texture::Load(const std::string& filePath)
    {
        stbi_set_flip_vertically_on_load(true);

        unsigned char* data = stbi_load(
            filePath.c_str(),
            &m_Width,
            &m_Height,
            &m_Channels,
            0);

        if (!data)
        {
            AE_ERROR("Failed to load texture: " + filePath);
            return false;
        }

        GLenum internalFormat = GL_RGB;
        GLenum dataFormat = GL_RGB;

        if (m_Channels == 4)
        {
            internalFormat = GL_RGBA;
            dataFormat = GL_RGBA;
        }
        else if (m_Channels == 3)
        {
            internalFormat = GL_RGB;
            dataFormat = GL_RGB;
        }
        else if (m_Channels == 1)
        {
            internalFormat = GL_RED;
            dataFormat = GL_RED;
        }

        glGenTextures(1, &m_RendererID);
        glBindTexture(GL_TEXTURE_2D, m_RendererID);

        glTexParameteri(GL_TEXTURE_2D,
            GL_TEXTURE_WRAP_S,
            GL_REPEAT);

        glTexParameteri(GL_TEXTURE_2D,
            GL_TEXTURE_WRAP_T,
            GL_REPEAT);

        glTexParameteri(GL_TEXTURE_2D,
            GL_TEXTURE_MIN_FILTER,
            GL_LINEAR_MIPMAP_LINEAR);

        glTexParameteri(GL_TEXTURE_2D,
            GL_TEXTURE_MAG_FILTER,
            GL_LINEAR);

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            internalFormat,
            m_Width,
            m_Height,
            0,
            dataFormat,
            GL_UNSIGNED_BYTE,
            data);

        glGenerateMipmap(GL_TEXTURE_2D);

        glBindTexture(GL_TEXTURE_2D, 0);

        stbi_image_free(data);

        AE_INFO("Texture Loaded: " + filePath);

        return true;
    }

    void Texture::Bind(unsigned int slot) const
    {
        glActiveTexture(GL_TEXTURE0 + slot);
        glBindTexture(GL_TEXTURE_2D, m_RendererID);
    }

    void Texture::Unbind() const
    {
        glBindTexture(GL_TEXTURE_2D, 0);
    }
}
#pragma once

#include <GL/glew.h>
#include <stb_image.h>
#include <vector>
#include <string>
#include <iostream>

class Cubemap
{
public:
    unsigned int textureID;

    // Constructor: loads a cubemap from 6 image files
    Cubemap(const std::vector<std::string> &faces)
    {
        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

        int width, height, nrChannels;
        for (unsigned int i = 0; i < faces.size(); i++)
        {
            unsigned char *data = stbi_load(faces[i].c_str(), &width, &height, &nrChannels, 0);
            if (data)
            {
                GLenum format = GL_RGB;
                if (nrChannels == 1)
                    format = GL_RED;
                else if (nrChannels == 3)
                    format = GL_RGB;
                else if (nrChannels == 4)
                    format = GL_RGBA;

                glTexImage2D(
                    GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
                    0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
                stbi_image_free(data);
                std::cout << "Loaded cubemap face: " << faces[i] << std::endl;
            }
            else
            {
                std::cout << "Cubemap texture failed to load at path: " << faces[i] << std::endl;
                stbi_image_free(data);
            }
        }

        // Set texture parameters
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

        std::cout << "Cubemap loaded successfully with ID: " << textureID << std::endl;
    }

    // Bind the cubemap texture
    void Bind(unsigned int unit = 0) const
    {
        glActiveTexture(GL_TEXTURE0 + unit);
        glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);
    }

    // Cleanup
    ~Cubemap()
    {
        glDeleteTextures(1, &textureID);
    }
};

// Utility function to load cubemap from a directory with standard naming
inline unsigned int LoadCubemap(const std::string &directory)
{
    std::vector<std::string> faces = {
        directory + "/px.png", // Right (+X)
        directory + "/nx.png", // Left (-X)
        directory + "/py.png", // Top (+Y)
        directory + "/ny.png", // Bottom (-Y)
        directory + "/pz.png", // Back (+Z)
        directory + "/nz.png"  // Front (-Z)
    };

    Cubemap *cubemap = new Cubemap(faces);
    return cubemap->textureID;
}

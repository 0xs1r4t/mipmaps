#pragma once

#include <GL/glew.h>
#include <vector>
#include <iostream>

class MipmapManager
{
public:
    // Mipmap settings
    struct Settings
    {
        int minFilter = 3; // 0-3: filtering modes
        int magFilter = 1; // 0-1: NEAREST, LINEAR
        bool useLODBias = false;
        float lodBias = 0.0f;
    } settings;

    GLuint checkerboardTexture;
    GLuint planeVAO, planeVBO;

    MipmapManager()
        : checkerboardTexture(0), planeVAO(0), planeVBO(0)
    {
    }

    ~MipmapManager()
    {
        cleanup();
    }

    void initialize()
    {
        createCheckerboardTexture();
        createPlane();
        updateTextureFilters();
    }

    void cleanup()
    {
        if (planeVAO)
            glDeleteVertexArrays(1, &planeVAO);
        if (planeVBO)
            glDeleteBuffers(1, &planeVBO);
        if (checkerboardTexture)
            glDeleteTextures(1, &checkerboardTexture);
        planeVAO = planeVBO = checkerboardTexture = 0;
    }

    void updateTextureFilters()
    {
        glBindTexture(GL_TEXTURE_2D, checkerboardTexture);

        // Set minification filter
        GLenum minFilters[] = {
            GL_NEAREST_MIPMAP_NEAREST, // 0: nearest neighbor
            GL_NEAREST_MIPMAP_LINEAR,  // 1: bilinear between mipmaps
            GL_LINEAR_MIPMAP_NEAREST,  // 2: bilinear on single level
            GL_LINEAR_MIPMAP_LINEAR    // 3: trilinear
        };
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minFilters[settings.minFilter]);

        // Set magnification filter
        GLenum magFilters[] = {GL_NEAREST, GL_LINEAR};
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magFilters[settings.magFilter]);

        // Set LOD bias
        if (settings.useLODBias)
        {
            glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, settings.lodBias);
        }
        else
        {
            glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, 0.0f);
        }
    }

    void renderPlane(GLuint shaderProgram)
    {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, checkerboardTexture);
        glUniform1i(glGetUniformLocation(shaderProgram, "checkerTexture"), 0);

        glBindVertexArray(planeVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);
    }

private:
    void createCheckerboardTexture()
    {
        const int baseSize = 512;
        std::vector<unsigned char> data(baseSize * baseSize * 3);

        int squareSize = 64; // 8x8 checkerboard
        for (int y = 0; y < baseSize; y++)
        {
            for (int x = 0; x < baseSize; x++)
            {
                bool isWhite = ((x / squareSize) + (y / squareSize)) % 2 == 0;
                int index = (y * baseSize + x) * 3;
                unsigned char color = isWhite ? 255 : 0;
                data[index] = color;
                data[index + 1] = color;
                data[index + 2] = color;
            }
        }

        glGenTextures(1, &checkerboardTexture);
        glBindTexture(GL_TEXTURE_2D, checkerboardTexture);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, baseSize, baseSize, 0, GL_RGB, GL_UNSIGNED_BYTE, data.data());
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

        std::cout << "Checkerboard texture created with mipmaps (512x512)" << std::endl;
    }

    void createPlane()
    {
        // Large plane with many texture repeats to show mipmap effects
        float planeVertices[] = {
            // positions          // texture coords (repeated 20x)
            -10.0f, -10.0f, 0.0f, 0.0f, 0.0f,
            10.0f, -10.0f, 0.0f, 20.0f, 0.0f,
            10.0f, 10.0f, 0.0f, 20.0f, 20.0f,
            -10.0f, -10.0f, 0.0f, 0.0f, 0.0f,
            10.0f, 10.0f, 0.0f, 20.0f, 20.0f,
            -10.0f, 10.0f, 0.0f, 0.0f, 20.0f};

        glGenVertexArrays(1, &planeVAO);
        glGenBuffers(1, &planeVBO);

        glBindVertexArray(planeVAO);
        glBindBuffer(GL_ARRAY_BUFFER, planeVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(planeVertices), planeVertices, GL_STATIC_DRAW);

        // Position attribute
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
        glEnableVertexAttribArray(0);
        // Texture coord attribute
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glBindVertexArray(0);

        std::cout << "Plane geometry created" << std::endl;
    }
};

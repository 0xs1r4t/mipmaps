#pragma once

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <vector>
#include <string>

#include "mipmap_manager.h"

// Color palette structure
struct ColorPalette
{
    std::string name;
    glm::vec3 colors[4];
};

const ColorPalette TEXTURE_PALETTE = {
    "Albedo (Texture)",
    {glm::vec3(1.0f), glm::vec3(1.0f), glm::vec3(1.0f), glm::vec3(1.0f)} // Not used, just placeholder
};

// Predefined and custom palettes
inline const std::vector<ColorPalette> PALETTES = {
    TEXTURE_PALETTE,
    {"Neopolitan", {glm::vec3(0.33f, 0.17f, 0.14f), glm::vec3(0.96f, 0.53f, 0.90f), glm::vec3(1.0f, 0.8f, 0.93f), glm::vec3(1.0f, 0.96f, 0.88f)}},
    {"Blueberry Lemon", {glm::vec3(0.35f, 0.18f, 0.43f), glm::vec3(0.33f, 0.30f, 0.65f), glm::vec3(0.87f, 0.37f, 0.72f), glm::vec3(1.0f, 1.0f, 0.62f)}},
    {"Strawberry Matcha", {glm::vec3(0.33f, 0.42f, 0.3f), glm::vec3(0.52f, 0.60f, 0.47f), glm::vec3(0.9f, 0.32f, 0.62f), glm::vec3(0.91f, 0.58f, 0.76f)}},
    {"Custom", {glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.33f, 0.33f, 0.33f), glm::vec3(0.67f, 0.67f, 0.67f), glm::vec3(1.0f, 1.0f, 1.0f)}}};
// Pixel size options
inline const float PIXEL_SIZES[] = {1.0f, 2.0f, 4.0f, 8.0f, 16.0f};
inline const char *PIXEL_SIZE_NAMES[] = {"1x", "2x", "4x", "8x", "16x"};

// Shader parameters structure
struct ShaderParams
{
    glm::vec3 lightPos = glm::vec3(-2.0f, 4.0f, -1.0f);
    float modelSpacing = 3.0f;
    int currentSkyboxIndex = 0;
    int currentTextureSet = 0;

    // Texture toggle controls
    bool showDiffuseMap = true;
    bool showNormalMap = true;
    bool usePaletteColors = true;
    bool useCubemapLighting = true;

    // Shading mode: 0=Normal Mapping, 1=Blinn-Phong, 2=Toon, 3=Cook-Torrance
    int shadingMode = 0;

    // colour palette
    int currentPaletteIndex = 0;

    // Normal mapping params
    float ambientStrength = 0.1f;
    float specularStrength = 0.2f;
    float shininess = 32.0f;

    // Blinn-Phong params
    float specularExponent = 32.0f;

    // Cook-Torrance params
    float roughness = 0.5f;
    float metallic = 0.0f;
    float F0 = 0.04f;

    // Animation controls
    bool animateModels = true;
    float rotationSpeed = 0.5f;
    glm::vec3 rotationAxis = glm::vec3(0.0f, 1.0f, 0.0f);
};

// Individual model configuration
struct ModelConfig
{
    std::string name;
    glm::vec3 basePosition;
    glm::vec3 rotationAxis;
    float rotationSpeed;
    bool animate;
    bool oscillate;
    float oscillateSpeed;
    float oscillateAmount;
};

class UIManager
{
public:
    UIManager();
    ~UIManager();

    void Initialize(GLFWwindow *window);
    void Shutdown();

    void BeginFrame();
    void Render();
    void EndFrame();

    void ApplyCustomStyle();

    // UI panels
    void RenderShaderControls(ShaderParams &params);
    void RenderCameraInfo(const glm::vec3 &position, float zoom);
    void RenderMipmapControls(MipmapManager &mipmapManager, int &currentSkyboxIndex);

    bool WantCaptureMouse() const;
    bool WantCaptureKeyboard() const;

private:
    bool m_showShaderControls = true;
    bool m_showCameraInfo = true;
    bool m_showMipmapControls = true;
};

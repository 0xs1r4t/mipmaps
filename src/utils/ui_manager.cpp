#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <filesystem>
#include <iostream>

#include "ui_manager.h"

UIManager::UIManager()
{
}

UIManager::~UIManager()
{
}

void UIManager::Initialize(GLFWwindow *window)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    const char *fontPath = "src/assets/fonts/AUTHENTICSans-90.otf";

    ImFont *font = io.Fonts->AddFontFromFileTTF(fontPath, 18.0f);

    if (font == nullptr)
    {
        std::cerr << "ERROR: Could not load font from: " << fontPath << std::endl;
        std::cerr << "Current working directory: " << std::filesystem::current_path() << std::endl;
        io.Fonts->AddFontDefault();
    }
    else
    {
        std::cout << "Successfully loaded font: " << fontPath << std::endl;
    }

    ImGui::StyleColorsDark();
    ApplyCustomStyle();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
}

void UIManager::Shutdown()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void UIManager::BeginFrame()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void UIManager::Render()
{
    ImGui::Render();
}

void UIManager::EndFrame()
{
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void UIManager::RenderShaderControls(ShaderParams &params)
{
    if (!m_showShaderControls)
        return;

    ImGui::Begin("Shader Parameters", &m_showShaderControls);

    // Shading Mode
    ImGui::Text("Shading Mode");
    ImGui::Separator();
    const char *shadingModes[] = {"Blinn-Phong", "Toon Shading", "Cook-Torrance"};
    ImGui::Combo("Mode", &params.shadingMode, shadingModes, IM_ARRAYSIZE(shadingModes));
    ImGui::Spacing();
    ImGui::Spacing();

    // Textures
    ImGui::Text("Textures");
    ImGui::Separator();
    const char *textureNames[] = {"None", "Aerial Rocks", "Damaged Plaster", "Metal Grate Rusty", "Painted"};
    ImGui::Combo("Texture Set", &params.currentTextureSet, textureNames, IM_ARRAYSIZE(textureNames));
    if (params.currentTextureSet > 0)
    {
        ImGui::Checkbox("Show Normal Map", &params.showNormalMap);
    }
    ImGui::Spacing();
    ImGui::Spacing();

    // Color Palette (always visible)
    ImGui::Text("Color Palette");
    ImGui::Separator();

    const char *currentPaletteName = PALETTES[params.currentPaletteIndex].name.c_str();
    if (ImGui::BeginCombo("Palette", currentPaletteName))
    {
        for (int i = 0; i < PALETTES.size(); i++)
        {
            bool isSelected = (params.currentPaletteIndex == i);
            if (ImGui::Selectable(PALETTES[i].name.c_str(), isSelected))
                params.currentPaletteIndex = i;
            if (isSelected)
                ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }

    // Only show color swatches if NOT using albedo/texture mode (index 0)
    if (params.currentPaletteIndex > 0)
    {
        ColorPalette &currentPalette = const_cast<ColorPalette &>(PALETTES[params.currentPaletteIndex]);
        bool isCustom = (params.currentPaletteIndex == PALETTES.size() - 1);

        for (int i = 0; i < 4; i++)
        {
            ImGui::PushID(i);
            if (isCustom)
            {
                ImGui::ColorEdit3(("Color " + std::to_string(i + 1)).c_str(),
                                  &currentPalette.colors[i].r, ImGuiColorEditFlags_NoAlpha);
            }
            else
            {
                ImVec4 color(currentPalette.colors[i].r, currentPalette.colors[i].g,
                             currentPalette.colors[i].b, 1.0f);
                ImGui::ColorButton("", color, ImGuiColorEditFlags_NoAlpha, ImVec2(40, 20));
                if (i < 3)
                    ImGui::SameLine();
            }
            ImGui::PopID();
        }
    }
    else
    {
        ImGui::Text("Using texture albedo");
    }

    ImGui::Spacing();
    ImGui::Spacing();

    // Lighting
    ImGui::Text("Lighting");
    ImGui::Separator();
    ImGui::SliderFloat3("Light Position", &params.lightPos.x, -10.0f, 10.0f);
    ImGui::Spacing();
    ImGui::Spacing();

    // Shader Settings
    if (params.shadingMode == 0)
    {
        ImGui::Text("Blinn-Phong Settings");
        ImGui::Separator();
        ImGui::SliderFloat("Ambient Strength", &params.ambientStrength, 0.0f, 1.0f);
        ImGui::SliderFloat("Specular Strength", &params.specularStrength, 0.0f, 1.0f);
        ImGui::SliderFloat("Specular Exponent", &params.specularExponent, 1.0f, 256.0f);
    }
    else if (params.shadingMode == 1)
    {
        ImGui::Text("Toon Shading");
        ImGui::Separator();
        ImGui::Text("Uses 4-level cel shading");
    }
    else if (params.shadingMode == 2)
    {
        ImGui::Text("Cook-Torrance PBR");
        ImGui::Separator();
        ImGui::SliderFloat("Roughness", &params.roughness, 0.01f, 1.0f);
        ImGui::SliderFloat("Metallic", &params.metallic, 0.0f, 1.0f);
        ImGui::SliderFloat("Reflectance", &params.F0, 0.01f, 0.9f);
    }

    // Skybox
    const char *skyboxNames[] = {"Outdoor", "Indoor"};
    ImGui::Combo("Skybox", &params.currentSkyboxIndex, skyboxNames, IM_ARRAYSIZE(skyboxNames));
    ImGui::Spacing();

    // Scene
    ImGui::Spacing();
    ImGui::Spacing();
    ImGui::Text("Scene");
    ImGui::Separator();
    ImGui::SliderFloat("Model Spacing", &params.modelSpacing, 1.0f, 8.0f);
    ImGui::SliderFloat("Rotation Speed", &params.rotationSpeed, 0.0f, 2.0f);
    ImGui::SliderFloat3("Rotation Axis", &params.rotationAxis.x, -1.0f, 1.0f);

    ImGui::End();
}

void UIManager::RenderMipmapControls(MipmapManager &mipmapManager, int &currentSkyboxIndex)
{
    if (!m_showMipmapControls)
        return;

    ImGui::Begin("Mipmap Controls", &m_showMipmapControls);

    ImGui::Text("Texture Filtering");
    ImGui::Separator();

    const char *minFilterNames[] = {
        "Nearest Mipmap Nearest",
        "Nearest Mipmap Linear",
        "Linear Mipmap Nearest",
        "Linear Mipmap Linear (Trilinear)"};

    if (ImGui::Combo("Minification Filter", &mipmapManager.settings.minFilter, minFilterNames, 4))
    {
        mipmapManager.updateTextureFilters();
    }
    ImGui::TextWrapped("Used when texture is far away (minified)");

    ImGui::Spacing();

    const char *magFilterNames[] = {"Nearest", "Linear"};
    if (ImGui::Combo("Magnification Filter", &mipmapManager.settings.magFilter, magFilterNames, 2))
    {
        mipmapManager.updateTextureFilters();
    }
    ImGui::TextWrapped("Used when texture is close (magnified)");

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Text("LOD (Level of Detail) Bias");
    ImGui::Separator();

    if (ImGui::Checkbox("Enable LOD Bias", &mipmapManager.settings.useLODBias))
    {
        mipmapManager.updateTextureFilters();
    }

    if (mipmapManager.settings.useLODBias)
    {
        if (ImGui::SliderFloat("Bias", &mipmapManager.settings.lodBias, -3.0f, 3.0f))
        {
            mipmapManager.updateTextureFilters();
        }
        ImGui::TextWrapped("Negative = sharper (higher res mipmap), Positive = blurrier (lower res mipmap)");
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Text("Environment");
    ImGui::Separator();
    const char *skyboxNames[] = {"Outdoor", "Indoor"};
    ImGui::Combo("Skybox", &currentSkyboxIndex, skyboxNames, 2);

    ImGui::End();
}

void UIManager::ApplyCustomStyle()
{
    ImGuiStyle &style = ImGui::GetStyle();
    // Sakura 🌸
    ImVec4 background = ImVec4(233.0f / 255.0f, 255.0f / 255.0f, 204.0f / 255.0f, 1.0f);
    ImVec4 foreground = ImVec4(84.0f / 255.0f, 43.0f / 255.0f, 35.0f / 255.0f, 1.0f);
    ImVec4 muted100 = ImVec4(255.0f / 255.0f, 204.0f / 255.0f, 237.0f / 255.0f, 1.0f);
    ImVec4 muted200 = ImVec4(245.0f / 255.0f, 135.0f / 255.0f, 229.0f / 255.0f, 1.0f);

    style.WindowRounding = 8.0f;
    style.ChildRounding = 6.0f;
    style.FrameRounding = 6.0f;
    style.PopupRounding = 8.0f;
    style.ScrollbarRounding = 8.0f;
    style.GrabRounding = 6.0f;
    style.TabRounding = 6.0f;

    style.WindowPadding = ImVec2(16.0f, 16.0f);
    style.FramePadding = ImVec2(12.0f, 6.0f);
    style.ItemSpacing = ImVec2(8.0f, 8.0f);
    style.ItemInnerSpacing = ImVec2(6.0f, 6.0f);
    style.IndentSpacing = 20.0f;

    style.WindowBorderSize = 2.0f;
    style.ChildBorderSize = 2.0f;
    style.PopupBorderSize = 2.0f;
    style.FrameBorderSize = 2.0f;

    style.AntiAliasedLines = true;
    style.AntiAliasedFill = true;

    ImVec4 *colors = style.Colors;

    colors[ImGuiCol_WindowBg] = background;
    colors[ImGuiCol_ChildBg] = muted100;
    colors[ImGuiCol_PopupBg] = background;
    colors[ImGuiCol_Border] = muted200;
    colors[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);

    colors[ImGuiCol_TitleBg] = ImVec4(background.x * 0.8f, background.y * 0.8f, background.z * 0.8f, 1.0f);
    colors[ImGuiCol_TitleBgActive] = muted100;
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4(background.x * 0.8f, background.y * 0.8f, background.z * 0.8f, 0.75f);

    colors[ImGuiCol_Text] = foreground;
    colors[ImGuiCol_TextDisabled] = ImVec4(foreground.x * 0.6f, foreground.y * 0.6f, foreground.z * 0.6f, 1.0f);

    colors[ImGuiCol_FrameBg] = ImVec4(background.x * 1.8f, background.y * 1.8f, background.z * 1.8f, 1.0f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(muted100.x * 1.1f, muted100.y * 1.1f, muted100.z * 1.1f, 1.0f);
    colors[ImGuiCol_FrameBgActive] = muted100;

    colors[ImGuiCol_Button] = muted100;
    colors[ImGuiCol_ButtonHovered] = muted200;
    colors[ImGuiCol_ButtonActive] = ImVec4(muted200.x * 0.85f, muted200.y * 0.85f, muted200.z * 0.85f, 1.0f);

    colors[ImGuiCol_Header] = ImVec4(muted100.x * 0.8f, muted100.y * 0.8f, muted100.z * 0.8f, 0.8f);
    colors[ImGuiCol_HeaderHovered] = muted200;
    colors[ImGuiCol_HeaderActive] = ImVec4(muted200.x * 1.05f, muted200.y * 1.05f, muted200.z * 1.05f, 1.0f);

    colors[ImGuiCol_SliderGrab] = muted200;
    colors[ImGuiCol_SliderGrabActive] = ImVec4(muted200.x * 1.15f, muted200.y * 1.15f, muted200.z * 1.15f, 1.0f);

    colors[ImGuiCol_CheckMark] = muted200;

    colors[ImGuiCol_ScrollbarBg] = ImVec4(background.x * 1.3f, background.y * 1.3f, background.z * 1.3f, 1.0f);
    colors[ImGuiCol_ScrollbarGrab] = muted100;
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(muted100.x * 1.3f, muted100.y * 1.3f, muted100.z * 1.3f, 1.0f);
    colors[ImGuiCol_ScrollbarGrabActive] = muted200;

    colors[ImGuiCol_Separator] = muted100;
    colors[ImGuiCol_SeparatorHovered] = muted200;
    colors[ImGuiCol_SeparatorActive] = ImVec4(muted200.x * 1.2f, muted200.y * 1.2f, muted200.z * 1.2f, 1.0f);

    colors[ImGuiCol_Tab] = ImVec4(background.x * 1.5f, background.y * 1.5f, background.z * 1.5f, 1.0f);
    colors[ImGuiCol_TabHovered] = muted200;
    colors[ImGuiCol_TabActive] = muted100;

    colors[ImGuiCol_ResizeGrip] = ImVec4(muted200.x, muted200.y, muted200.z, 0.5f);
    colors[ImGuiCol_ResizeGripHovered] = ImVec4(muted200.x * 1.2f, muted200.y * 1.2f, muted200.z * 1.2f, 0.7f);
    colors[ImGuiCol_ResizeGripActive] = muted200;
}

bool UIManager::WantCaptureMouse() const
{
    return ImGui::GetIO().WantCaptureMouse;
}

bool UIManager::WantCaptureKeyboard() const
{
    return ImGui::GetIO().WantCaptureKeyboard;
}

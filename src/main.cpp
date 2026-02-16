#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

#include "camera.h"
#include "camera_controller.h"
#include "shader.h"
#include "mipmap_manager.h"
#include "cubemap.h"
#include "ui_manager.h"

// Global pointers for callbacks
CameraController *g_cameraController = nullptr;
UIManager *g_uiManager = nullptr;

// Window settings
const unsigned int SCR_WIDTH = 1600;
const unsigned int SCR_HEIGHT = 1200;

// Callbacks
void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void mouse_callback(GLFWwindow *window, double xpos, double ypos);
void mouse_button_callback(GLFWwindow *window, int button, int action, int mods);
void scroll_callback(GLFWwindow *window, double xoffset, double yoffset);
void processInput(GLFWwindow *window, float deltaTime);

int main()
{
    // Initialize GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // Create window
    GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Mipmap Visualization", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // Initialize GLEW
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
    {
        std::cout << "Failed to initialize GLEW" << std::endl;
        return -1;
    }

    // Configure OpenGL
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);

    // Initialize camera and controller
    Camera camera(glm::vec3(0.0f, 2.0f, 3.0f));
    CameraController cameraController(&camera, SCR_WIDTH, SCR_HEIGHT);
    cameraController.SetTarget(glm::vec3(0.0f, 0.0f, -10.0f));
    g_cameraController = &cameraController;

    // Initialize UI
    UIManager uiManager;
    uiManager.Initialize(window);
    g_uiManager = &uiManager;

    // Load shaders
    Shader mipmapShader("src/shaders/mipmap.vert", "src/shaders/mipmap.frag");
    Shader skyboxShader("src/shaders/skybox.vert", "src/shaders/skybox.frag");

    // Initialize mipmap manager
    MipmapManager mipmapManager;
    mipmapManager.initialize();

    // Load skyboxes
    std::vector<std::string> outdoorFaces = {
        "src/assets/cubemaps/outdoor/px.png", "src/assets/cubemaps/outdoor/nx.png",
        "src/assets/cubemaps/outdoor/py.png", "src/assets/cubemaps/outdoor/ny.png",
        "src/assets/cubemaps/outdoor/pz.png", "src/assets/cubemaps/outdoor/nz.png"};
    std::vector<std::string> indoorFaces = {
        "src/assets/cubemaps/indoor/px.png", "src/assets/cubemaps/indoor/nx.png",
        "src/assets/cubemaps/indoor/py.png", "src/assets/cubemaps/indoor/ny.png",
        "src/assets/cubemaps/indoor/pz.png", "src/assets/cubemaps/indoor/nz.png"};

    Cubemap outdoorCubemap(outdoorFaces);
    Cubemap indoorCubemap(indoorFaces);
    int currentSkyboxIndex = 0;

    // Skybox geometry
    float skyboxVertices[] = {
        -1.0f, 1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 1.0f, -1.0f, -1.0f,
        1.0f, -1.0f, -1.0f, 1.0f, 1.0f, -1.0f, -1.0f, 1.0f, -1.0f,
        -1.0f, -1.0f, 1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 1.0f, -1.0f,
        -1.0f, 1.0f, -1.0f, -1.0f, 1.0f, 1.0f, -1.0f, -1.0f, 1.0f,
        1.0f, -1.0f, -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1.0f, 1.0f, -1.0f, -1.0f,
        -1.0f, -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f, 1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 1.0f,
        -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 1.0f,
        1.0f, 1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, -1.0f,
        -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 1.0f, 1.0f, -1.0f, -1.0f,
        1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f};

    GLuint skyboxVAO, skyboxVBO;
    glGenVertexArrays(1, &skyboxVAO);
    glGenBuffers(1, &skyboxVBO);
    glBindVertexArray(skyboxVAO);
    glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glBindVertexArray(0);

    // Timing
    float deltaTime = 0.0f;
    float lastFrame = 0.0f;

    std::cout << "Mipmap visualization initialized successfully!" << std::endl;

    // Render loop
    while (!glfwWindowShouldClose(window))
    {
        // Calculate delta time
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // Input
        processInput(window, deltaTime);

        // Clear buffers
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // View and projection matrices
        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom),
                                                (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);

        // Render skybox
        glDepthFunc(GL_LEQUAL);
        skyboxShader.use();
        glm::mat4 skyboxView = glm::mat4(glm::mat3(view));
        skyboxShader.setMat4("view", skyboxView);
        skyboxShader.setMat4("projection", projection);

        glBindVertexArray(skyboxVAO);
        if (currentSkyboxIndex == 0)
            outdoorCubemap.Bind(0);
        else
            indoorCubemap.Bind(0);
        skyboxShader.setInt("skybox", 0);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);
        glDepthFunc(GL_LESS);

        // Render checkerboard plane
        mipmapShader.use();
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f));
        model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));

        mipmapShader.setMat4("model", model);
        mipmapShader.setMat4("view", view);
        mipmapShader.setMat4("projection", projection);

        mipmapManager.renderPlane(mipmapShader.ID);

        // Render UI
        uiManager.BeginFrame();
        uiManager.RenderMipmapControls(mipmapManager, currentSkyboxIndex);
        uiManager.Render();
        uiManager.EndFrame();

        // Swap buffers and poll events
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Cleanup
    glDeleteVertexArrays(1, &skyboxVAO);
    glDeleteBuffers(1, &skyboxVBO);
    mipmapManager.cleanup();
    uiManager.Shutdown();
    glfwTerminate();

    return 0;
}

void processInput(GLFWwindow *window, float deltaTime)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (g_cameraController && g_uiManager && !g_uiManager->WantCaptureKeyboard())
        g_cameraController->ProcessKeyboard(window, deltaTime);
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow *window, double xpos, double ypos)
{
    if (g_cameraController && g_uiManager && !g_uiManager->WantCaptureMouse())
        g_cameraController->ProcessMouseMovement(xpos, ypos);
}

void mouse_button_callback(GLFWwindow *window, int button, int action, int mods)
{
    if (g_cameraController && g_uiManager && !g_uiManager->WantCaptureMouse())
        g_cameraController->ProcessMouseButton(window, button, action);
}

void scroll_callback(GLFWwindow *window, double xoffset, double yoffset)
{
    if (g_cameraController && g_uiManager && !g_uiManager->WantCaptureMouse())
        g_cameraController->ProcessMouseScroll(yoffset);
}

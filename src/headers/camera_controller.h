#pragma once

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "camera.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

class CameraController
{
public:
    CameraController(Camera *cam, float screenWidth, float screenHeight)
        : camera(cam), screenWidth(screenWidth), screenHeight(screenHeight),
          lastX(screenWidth / 2.0f), lastY(screenHeight / 2.0f),
          firstMouse(true), orbiting(false), panning(false),
          distance(5.0f), target(0.0f, 0.0f, 0.0f),
          orientation(glm::quat(1.0f, 0.0f, 0.0f, 0.0f))
    {
        updateCameraPosition();
    }

    void ProcessMouseButton(GLFWwindow *window, int button, int action)
    {
        // Middle mouse button
        if (button == GLFW_MOUSE_BUTTON_MIDDLE && action == GLFW_PRESS)
        {
            if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS ||
                glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS)
            {
                panning = true;
            }
            else
            {
                orbiting = true;
            }
            firstMouse = true;
        }

        if (button == GLFW_MOUSE_BUTTON_MIDDLE && action == GLFW_RELEASE)
        {
            orbiting = false;
            panning = false;
        }

        // LEFT CLICK ALTERNATIVES (trackpad friendly)
        // Left click + Alt = Orbit (like Blender)
        if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
        {
            bool alt = glfwGetKey(window, GLFW_KEY_LEFT_ALT) == GLFW_PRESS ||
                       glfwGetKey(window, GLFW_KEY_RIGHT_ALT) == GLFW_PRESS;
            bool shift = glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS ||
                         glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS;

            if (alt && shift)
            {
                panning = true;
                firstMouse = true;
            }
            else if (alt)
            {
                orbiting = true;
                firstMouse = true;
            }
        }

        if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE)
        {
            orbiting = false;
            panning = false;
        }

        // RIGHT CLICK = Pan (trackpad friendly)
        if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS)
        {
            panning = true;
            firstMouse = true;
        }

        if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_RELEASE)
        {
            panning = false;
        }
    }

    void ProcessMouseMovement(double xposIn, double yposIn)
    {
        float xpos = static_cast<float>(xposIn);
        float ypos = static_cast<float>(yposIn);

        if (firstMouse)
        {
            lastX = xpos;
            lastY = ypos;
            firstMouse = false;
            return;
        }

        float xoffset = xpos - lastX;
        float yoffset = lastY - ypos;
        lastX = xpos;
        lastY = ypos;

        if (orbiting)
        {
            float sensitivity = 0.005f;

            // Horizontal rotation (yaw) - around world up axis
            glm::quat yawRotation = glm::angleAxis(
                -xoffset * sensitivity,
                glm::vec3(0.0f, 1.0f, 0.0f));

            // Vertical rotation (pitch) - around camera's right axis
            glm::vec3 right = glm::normalize(glm::cross(
                camera->Front, glm::vec3(0.0f, 1.0f, 0.0f)));
            glm::quat pitchRotation = glm::angleAxis(
                -yoffset * sensitivity,
                right);

            // Combine rotations
            orientation = glm::normalize(pitchRotation * yawRotation * orientation);

            updateCameraPosition();
        }
        else if (panning)
        {
            float sensitivity = 0.005f * distance;

            glm::vec3 right = glm::normalize(glm::cross(
                camera->Front, camera->Up));
            glm::vec3 up = camera->Up;

            target -= right * xoffset * sensitivity;
            target += up * yoffset * sensitivity;

            updateCameraPosition();
        }
    }

    void ProcessMouseScroll(double yoffset)
    {
        float zoomSpeed = 0.3f;
        distance -= static_cast<float>(yoffset) * zoomSpeed;

        if (distance < 0.1f)
            distance = 0.1f;
        if (distance > 100.0f)
            distance = 100.0f;

        updateCameraPosition();
    }

    void ProcessKeyboard(GLFWwindow *window, float deltaTime)
    {
        bool ctrl = glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS ||
                    glfwGetKey(window, GLFW_KEY_RIGHT_CONTROL) == GLFW_PRESS;

        bool alt = glfwGetKey(window, GLFW_KEY_LEFT_ALT) == GLFW_PRESS ||
                   glfwGetKey(window, GLFW_KEY_RIGHT_ALT) == GLFW_PRESS;

        // Reset view
        if (glfwGetKey(window, GLFW_KEY_HOME) == GLFW_PRESS)
            resetView();

        // Frame target
        if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
            frameTarget();

        // ARROW KEYS for rotation (trackpad friendly!)
        float rotSpeed = 50.0f * deltaTime; // degrees per second
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        {
            glm::quat rot = glm::angleAxis(glm::radians(rotSpeed), glm::vec3(0.0f, 1.0f, 0.0f));
            orientation = glm::normalize(rot * orientation);
            updateCameraPosition();
        }
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        {
            glm::quat rot = glm::angleAxis(glm::radians(-rotSpeed), glm::vec3(0.0f, 1.0f, 0.0f));
            orientation = glm::normalize(rot * orientation);
            updateCameraPosition();
        }
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        {
            glm::vec3 right = glm::normalize(glm::cross(camera->Front, glm::vec3(0.0f, 1.0f, 0.0f)));
            glm::quat rot = glm::angleAxis(glm::radians(rotSpeed), right);
            orientation = glm::normalize(rot * orientation);
            updateCameraPosition();
        }
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        {
            glm::vec3 right = glm::normalize(glm::cross(camera->Front, glm::vec3(0.0f, 1.0f, 0.0f)));
            glm::quat rot = glm::angleAxis(glm::radians(-rotSpeed), right);
            orientation = glm::normalize(rot * orientation);
            updateCameraPosition();
        }

        // WASD for panning (trackpad friendly!)
        float panSpeed = 2.0f * deltaTime * distance;
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        {
            target += camera->Up * panSpeed;
            updateCameraPosition();
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        {
            target -= camera->Up * panSpeed;
            updateCameraPosition();
        }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        {
            glm::vec3 right = glm::normalize(glm::cross(camera->Front, camera->Up));
            target -= right * panSpeed;
            updateCameraPosition();
        }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        {
            glm::vec3 right = glm::normalize(glm::cross(camera->Front, camera->Up));
            target += right * panSpeed;
            updateCameraPosition();
        }

        // Q/E for zoom (trackpad friendly!)
        if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        {
            distance += 5.0f * deltaTime;
            if (distance > 100.0f)
                distance = 100.0f;
            updateCameraPosition();
        }
        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        {
            distance -= 5.0f * deltaTime;
            if (distance < 0.1f)
                distance = 0.1f;
            updateCameraPosition();
        }

        // Viewport presets - NumPad keys
        if (glfwGetKey(window, GLFW_KEY_KP_1) == GLFW_PRESS)
            ctrl ? viewBack() : viewFront();

        if (glfwGetKey(window, GLFW_KEY_KP_3) == GLFW_PRESS)
            ctrl ? viewLeft() : viewRight();

        if (glfwGetKey(window, GLFW_KEY_KP_7) == GLFW_PRESS)
            ctrl ? viewBottom() : viewTop();

        // Viewport presets - Regular number keys (with Alt modifier)
        if (alt)
        {
            if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
                ctrl ? viewBack() : viewFront();

            if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
                ctrl ? viewLeft() : viewRight();

            if (glfwGetKey(window, GLFW_KEY_7) == GLFW_PRESS)
                ctrl ? viewBottom() : viewTop();

            // Bonus: isometric views
            if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
                setView(target, distance, 45.0f, 35.264f);

            if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS)
                setView(target, distance, -45.0f, 35.264f);

            if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS)
                setView(target, distance, 135.0f, 35.264f);

            if (glfwGetKey(window, GLFW_KEY_8) == GLFW_PRESS)
                setView(target, distance, -135.0f, 35.264f);
        }
    }

    Camera *GetCamera() { return camera; }

    void SetTarget(const glm::vec3 &newTarget)
    {
        target = newTarget;
        updateCameraPosition();
    }

    glm::vec3 GetTarget() const { return target; }

    void resetView()
    {
        distance = 5.0f;
        target = glm::vec3(0.0f, 0.0f, 0.0f);

        float yaw = glm::radians(45.0f);
        float pitch = glm::radians(30.0f);

        glm::quat qYaw = glm::angleAxis(yaw, glm::vec3(0.0f, 1.0f, 0.0f));
        glm::quat qPitch = glm::angleAxis(pitch, glm::vec3(1.0f, 0.0f, 0.0f));
        orientation = qYaw * qPitch;

        updateCameraPosition();
    }

    void frameTarget(float objectRadius = 2.0f)
    {
        float fov = glm::radians(45.0f);
        distance = objectRadius / glm::tan(fov / 2.0f) * 1.5f;

        if (distance < 0.5f)
            distance = 0.5f;
        if (distance > 100.0f)
            distance = 100.0f;

        updateCameraPosition();
    }

    void viewFront() { setView(target, distance, 0.0f, 0.0f); }
    void viewRight() { setView(target, distance, 90.0f, 0.0f); }
    void viewTop() { setView(target, distance, 0.0f, 90.0f); }
    void viewBack() { setView(target, distance, 180.0f, 0.0f); }
    void viewLeft() { setView(target, distance, -90.0f, 0.0f); }
    void viewBottom() { setView(target, distance, 0.0f, -90.0f); }

private:
    Camera *camera;
    float screenWidth, screenHeight;

    float lastX, lastY;
    bool firstMouse;
    bool orbiting;
    bool panning;

    float distance;
    glm::vec3 target;
    glm::quat orientation;

    void updateCameraPosition()
    {
        glm::mat4 rotationMatrix = glm::mat4_cast(orientation);

        glm::vec3 forward = glm::vec3(0.0f, 0.0f, -1.0f);
        glm::vec3 rotatedForward = glm::normalize(
            glm::vec3(rotationMatrix * glm::vec4(forward, 0.0f)));

        camera->Position = target - rotatedForward * distance;
        camera->Front = rotatedForward;

        camera->Right = glm::normalize(
            glm::vec3(rotationMatrix * glm::vec4(1.0f, 0.0f, 0.0f, 0.0f)));
        camera->Up = glm::normalize(
            glm::vec3(rotationMatrix * glm::vec4(0.0f, 1.0f, 0.0f, 0.0f)));
    }

    void setView(const glm::vec3 &newTarget, float newDistance, float yawDegrees, float pitchDegrees)
    {
        target = newTarget;
        distance = newDistance;

        glm::quat qYaw = glm::angleAxis(glm::radians(yawDegrees), glm::vec3(0.0f, 1.0f, 0.0f));
        glm::quat qPitch = glm::angleAxis(glm::radians(pitchDegrees), glm::vec3(1.0f, 0.0f, 0.0f));
        orientation = qYaw * qPitch;

        updateCameraPosition();
    }
};

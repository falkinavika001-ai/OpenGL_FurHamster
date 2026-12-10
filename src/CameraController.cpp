#include "FurHamster.h"
using namespace AppState;


void CameraController::keyCallback(
    GLFWwindow* window,
    int key,
    int scancode,
    int action,
    int mods
)
{
    if (action != GLFW_PRESS) {
        return;
    }

    bool changed = false;

    switch (key) {

    case GLFW_KEY_ESCAPE:
        glfwSetWindowShouldClose(window, true);
        break;

        // Плотность
    case GLFW_KEY_EQUAL:
    case GLFW_KEY_KP_ADD:
        hairsPerPart = std::min(
            hairsPerPart + 500,
            MAX_HAIRS
        );
        changed = true;
        break;

    case GLFW_KEY_MINUS:
    case GLFW_KEY_KP_SUBTRACT:
        hairsPerPart = std::max(
            hairsPerPart - 500,
            500
        );
        changed = true;
        break;

        // Длина
    case GLFW_KEY_RIGHT_BRACKET:
        furLength = std::min(
            furLength + 0.005f,
            0.09f
        );
        changed = true;
        break;

    case GLFW_KEY_LEFT_BRACKET:
        furLength = std::max(
            furLength - 0.005f,
            0.015f
        );
        changed = true;
        break;

        // Цвет
    case GLFW_KEY_1:
        furColorMode = 0;
        changed = true;
        break;

    case GLFW_KEY_2:
        furColorMode = 1;
        changed = true;
        break;

    case GLFW_KEY_3:
        furColorMode = 2;
        changed = true;
        break;

    case GLFW_KEY_4:
        furColorMode = 3;
        changed = true;
        break;

        // Сброс
    case GLFW_KEY_R:
        hairsPerPart = 8000;
        furLength = 0.045f;
        furColorMode = 0;
        changed = true;
        break;
    }

    if (changed) {
        FurRenderer::rebuild();
    }
}


void CameraController::mouseButtonCallback(
    GLFWwindow* window,
    int button,
    int action,
    int mods
)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        mousePressed = (action == GLFW_PRESS);

        if (mousePressed) {
            firstMouse = true;
        }
    }
}


void CameraController::cursorPositionCallback(
    GLFWwindow* window,
    double xpos,
    double ypos
)
{
    if (!mousePressed) {
        return;
    }

    if (firstMouse) {
        lastMouseX = static_cast<float>(xpos);
        lastMouseY = static_cast<float>(ypos);
        firstMouse = false;
    }

    float xOffset =
        static_cast<float>(xpos) - lastMouseX;

    float yOffset =
        lastMouseY - static_cast<float>(ypos);

    lastMouseX = static_cast<float>(xpos);
    lastMouseY = static_cast<float>(ypos);

    cameraYaw += xOffset * 0.4f;
    cameraPitch += yOffset * 0.4f;

    cameraPitch = glm::clamp(
        cameraPitch,
        -65.0f,
        65.0f
    );
}


void CameraController::scrollCallback(
    GLFWwindow* window,
    double xoffset,
    double yoffset
)
{
    cameraDistance -=
        static_cast<float>(yoffset) * 0.3f;

    cameraDistance = glm::clamp(
        cameraDistance,
        2.5f,
        10.0f
    );
}

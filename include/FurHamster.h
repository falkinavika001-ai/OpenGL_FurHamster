#pragma once
#define NOMINMAX
#define GLFW_INCLUDE_NONE
#include <windows.h>
#include <clocale>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include <algorithm>
#include <cstddef>

namespace AppState {
    constexpr int WINDOW_WIDTH = 1100;
    constexpr int WINDOW_HEIGHT = 800;
    constexpr int MAX_HAIRS = 16000;
    constexpr float PI = 3.14159265359f;
    constexpr float GOLDEN_ANGLE = 2.39996323f;
    extern int hairsPerPart;
    extern float furLength;
    extern int furColorMode;
    extern float cameraYaw, cameraPitch, cameraDistance;
    extern float lastMouseX, lastMouseY;
    extern bool firstMouse, mousePressed;
    extern unsigned int shaderProgram;
    struct Vertex { glm::vec3 position; glm::vec3 normal; glm::vec3 color; };
    struct Mesh { unsigned int VAO=0, VBO=0, EBO=0; int indexCount=0; };
    struct FurMesh { unsigned int VAO=0, VBO=0; int vertexCount=0; };
    struct FurPart {
        glm::vec3 position, scale, rotation;
        bool cream, faceMask;
        float densityMultiplier, widthMultiplier;
        bool bodyPattern=false;
    };
    extern Mesh hamsterSphere;
    extern FurMesh hamsterFur;
}

class ShaderProgram { public: static unsigned int create(); };
class FurGenerator {
public:
    static glm::vec3 getGoldColor(); static glm::vec3 getCreamColor();
    static void addTriangle(std::vector<AppState::Vertex>&, glm::vec3, glm::vec3, glm::vec3, glm::vec3, glm::vec3, glm::vec3, glm::vec3);
    static void addHairSegment(std::vector<AppState::Vertex>&, glm::vec3, glm::vec3, glm::vec3, glm::vec3, glm::vec3, glm::vec3, glm::vec3);
    static void generateOneHair(std::vector<AppState::Vertex>&, glm::vec3, glm::vec3, float, float, glm::vec3, std::mt19937&);
    static float smoothStep(float, float, float);
    static void generateFurLayer(std::vector<AppState::Vertex>&, const AppState::FurPart&, int, float, float, float, float, float, std::mt19937&);
    static std::vector<AppState::Vertex> generateFur(int, float);
};
class HamsterGeometry {
public:
    static AppState::Mesh createSphere(int segments=48, int rings=36);
    static std::vector<AppState::FurPart> getFurParts();
    static glm::mat4 getPartMatrix(const AppState::FurPart&);
    static float calculateSurfaceArea(glm::vec3);
    static bool isFaceArea(const glm::vec3&);
    static void drawPart(glm::vec3, glm::vec3, glm::vec3, glm::vec3 rotation=glm::vec3(0.0f));
    static void drawHamsterBase(); static void drawHamsterDetails();
};
class FurRenderer { public: static AppState::FurMesh createFurMesh(const std::vector<AppState::Vertex>&); static void rebuild(); static void draw(); };
class CameraController { public: static void keyCallback(GLFWwindow*,int,int,int,int); static void mouseButtonCallback(GLFWwindow*,int,int,int); static void cursorPositionCallback(GLFWwindow*,double,double); static void scrollCallback(GLFWwindow*,double,double); };
class Application { public: static int run(); };

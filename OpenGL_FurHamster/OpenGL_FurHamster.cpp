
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

// ============================================================
// 1. НАСТРОЙКИ
// ============================================================

const int WINDOW_WIDTH = 1100;
const int WINDOW_HEIGHT = 800;

int hairsPerPart = 8000;
const int MAX_HAIRS = 16000;

float furLength = 0.045f;
int furColorMode = 0;

float cameraYaw = -90.0f;
float cameraPitch = 10.0f;
float cameraDistance = 4.8f;

float lastMouseX = 0.0f;
float lastMouseY = 0.0f;

bool firstMouse = true;
bool mousePressed = false;

unsigned int shaderProgram = 0;

const float PI = 3.14159265359f;
const float GOLDEN_ANGLE = 2.39996323f;

// ============================================================
// 2. СТРУКТУРЫ
// ============================================================

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec3 color;
};

struct Mesh {
    unsigned int VAO = 0;
    unsigned int VBO = 0;
    unsigned int EBO = 0;
    int indexCount = 0;
};

struct FurMesh {
    unsigned int VAO = 0;
    unsigned int VBO = 0;
    int vertexCount = 0;
};

struct FurPart {
    glm::vec3 position;
    glm::vec3 scale;
    glm::vec3 rotation;

    bool cream;
    bool faceMask;

    float densityMultiplier;
    float widthMultiplier;
    bool bodyPattern = false; // Кремовая зона на передней нижней части туловища
};

// ============================================================
// 3. ГЛОБАЛЬНЫЕ ОБЪЕКТЫ
// ============================================================

Mesh hamsterSphere;
FurMesh hamsterFur;

// ============================================================
// 4. ШЕЙДЕРЫ
// ============================================================

const char* vertexShaderSource = R"(
#version 330 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec3 aColor;

out vec3 FragPos;
out vec3 Normal;
out vec3 VertexColor;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    vec4 worldPosition = model * vec4(aPos, 1.0);

    FragPos = worldPosition.xyz;

    Normal = normalize(
        mat3(transpose(inverse(model))) * aNormal
    );

    VertexColor = aColor;

    gl_Position = projection * view * worldPosition;
}
)";

const char* fragmentShaderSource = R"(
#version 330 core

in vec3 FragPos;
in vec3 Normal;
in vec3 VertexColor;

out vec4 FragColor;

uniform vec3 objectColor;
uniform vec3 lightPosition;
uniform vec3 fillLightPosition;
uniform vec3 rimLightPosition;
uniform vec3 viewPosition;
uniform float materialType;

void main()
{
    vec3 norm = normalize(Normal);

    // Двустороннее освещение лент волосков:
    // обратная сторона не становится искусственно тёмной.
    if (!gl_FrontFacing) {
        norm = -norm;
    }

    vec3 lightDir = normalize(lightPosition - FragPos);
    vec3 fillDir = normalize(fillLightPosition - FragPos);
    vec3 rimDir = normalize(rimLightPosition - FragPos);
    vec3 viewDir = normalize(viewPosition - FragPos);

    // Основной и заполняющий свет с мягким переходом.
    float keyDiffuse = max(dot(norm, lightDir), 0.0);
    float fillDiffuse = max(dot(norm, fillDir), 0.0);

    // Небольшой рассеянный свет не даёт теневым сторонам
    // меха проваливаться в слишком тёмный цвет.
    float ambient = materialType > 0.5 ? 0.84 : 0.76;

    float wrappedKey = max(
        (dot(norm, lightDir) + 0.28) / 1.28,
        0.0
    );

    float wrappedFill = max(
        (dot(norm, fillDir) + 0.35) / 1.35,
        0.0
    );

    float rim = pow(
        1.0 - max(dot(norm, viewDir), 0.0),
        2.2
    ) * max(dot(norm, rimDir), 0.0);

    vec3 halfVector = normalize(lightDir + viewDir);
    float specular = pow(
        max(dot(norm, halfVector), 0.0),
        materialType > 0.5 ? 20.0 : 36.0
    );

    vec3 baseColor = objectColor * VertexColor;

    float keyStrength = materialType > 0.5 ? 0.16 : 0.24;
    float fillStrength = materialType > 0.5 ? 0.20 : 0.19;
    float rimStrength = materialType > 0.5 ? 0.075 : 0.055;
    float specularStrength = materialType > 0.5 ? 0.025 : 0.09;

    vec3 result =
        baseColor * ambient +
        baseColor * wrappedKey * keyStrength +
        baseColor * wrappedFill * fillStrength +
        baseColor * rim * rimStrength +
        vec3(1.0) * specular * specularStrength;

    FragColor = vec4(result, 1.0);
}
)";

// ============================================================
// 5. СОЗДАНИЕ ШЕЙДЕРОВ
// ============================================================

unsigned int createShaderProgram()
{
    int success = 0;
    char infoLog[1024];

    unsigned int vertexShader =
        glCreateShader(GL_VERTEX_SHADER);

    glShaderSource(
        vertexShader,
        1,
        &vertexShaderSource,
        nullptr
    );

    glCompileShader(vertexShader);

    glGetShaderiv(
        vertexShader,
        GL_COMPILE_STATUS,
        &success
    );

    if (!success) {
        glGetShaderInfoLog(
            vertexShader,
            1024,
            nullptr,
            infoLog
        );

        std::cerr << "Ошибка вершинного шейдера:\n"
            << infoLog << std::endl;

        glDeleteShader(vertexShader);
        return 0;
    }

    unsigned int fragmentShader =
        glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(
        fragmentShader,
        1,
        &fragmentShaderSource,
        nullptr
    );

    glCompileShader(fragmentShader);

    glGetShaderiv(
        fragmentShader,
        GL_COMPILE_STATUS,
        &success
    );

    if (!success) {
        glGetShaderInfoLog(
            fragmentShader,
            1024,
            nullptr,
            infoLog
        );

        std::cerr << "Ошибка фрагментного шейдера:\n"
            << infoLog << std::endl;

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        return 0;
    }

    unsigned int program = glCreateProgram();

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);

    glLinkProgram(program);

    glGetProgramiv(
        program,
        GL_LINK_STATUS,
        &success
    );

    if (!success) {
        glGetProgramInfoLog(
            program,
            1024,
            nullptr,
            infoLog
        );

        std::cerr << "Ошибка компоновки шейдеров:\n"
            << infoLog << std::endl;

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        glDeleteProgram(program);

        return 0;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}

// ============================================================
// 6. ЦВЕТА ШЕРСТИ
// ============================================================

glm::vec3 getGoldColor()
{
    switch (furColorMode) {
    case 0:
        return { 0.88f, 0.65f, 0.40f };

    case 1:
        return { 0.58f, 0.39f, 0.25f };

    case 2:
        return { 0.55f, 0.57f, 0.62f };

    case 3:
        return { 0.94f, 0.87f, 0.76f };

    default:
        return { 0.88f, 0.65f, 0.40f };
    }
}

glm::vec3 getCreamColor()
{
    switch (furColorMode) {
    case 0:
        return { 0.98f, 0.91f, 0.79f };

    case 1:
        return { 0.88f, 0.77f, 0.63f };

    case 2:
        return { 0.92f, 0.93f, 0.95f };

    case 3:
        return { 1.00f, 0.97f, 0.90f };

    default:
        return { 0.98f, 0.91f, 0.79f };
    }
}

// ============================================================
// 7. СОЗДАНИЕ СФЕРЫ
// ============================================================

Mesh createSphere(int segments = 48, int rings = 36)
{
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    for (int y = 0; y <= rings; ++y) {
        float phi = float(y) / float(rings) * PI;

        for (int x = 0; x <= segments; ++x) {
            float theta =
                float(x) / float(segments) * 2.0f * PI;

            glm::vec3 p(
                std::sin(phi) * std::cos(theta),
                std::cos(phi),
                std::sin(phi) * std::sin(theta)
            );

            vertices.push_back({
                p,
                glm::normalize(p),
                glm::vec3(1.0f)
                });
        }
    }

    for (int y = 0; y < rings; ++y) {
        for (int x = 0; x < segments; ++x) {
            unsigned int a =
                y * (segments + 1) + x;

            unsigned int b = a + segments + 1;

            indices.push_back(a);
            indices.push_back(b);
            indices.push_back(a + 1);

            indices.push_back(a + 1);
            indices.push_back(b);
            indices.push_back(b + 1);
        }
    }

    Mesh mesh;

    glGenVertexArrays(1, &mesh.VAO);
    glGenBuffers(1, &mesh.VBO);
    glGenBuffers(1, &mesh.EBO);

    glBindVertexArray(mesh.VAO);

    glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh.EBO);

    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        indices.size() * sizeof(unsigned int),
        indices.data(),
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, position)
    );
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, normal)
    );
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(
        2, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, color)
    );
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

    mesh.indexCount = static_cast<int>(indices.size());

    return mesh;
}

// ============================================================
// 8. ЧАСТИ ТЕЛА ХОМЯКА
// ============================================================

std::vector<FurPart> getFurParts()
{
    return {
        // Основное туловище. Кремовый участок формируется маской цвета,
        // а не отдельной выступающей сферой.
        {
            { 0.0f, 0.0f, 0.0f },
            { 0.76f, 0.79f, 0.66f },
            { 0, 0, 0 },
            false, false,
            1.85f, 1.0f, true
        },

        // Голова сильнее перекрывает туловище, чтобы уменьшить видимую границу.
        {
            { 0.0f, 0.64f, 0.08f },
            { 0.57f, 0.55f, 0.53f },
            { 0, 0, 0 },
            false, true,
            1.65f, 0.95f
        },

        // Более компактные щёки, слегка утопленные в голову.
        {
            { -0.22f, 0.57f, 0.49f },
            { 0.205f, 0.17f, 0.145f },
            { 0, 0, 0 },
            true, false,
            1.65f, 1.0f
        },
        {
            { 0.22f, 0.57f, 0.49f },
            { 0.205f, 0.17f, 0.145f },
            { 0, 0, 0 },
            true, false,
            1.65f, 1.0f
        },

        // Уши
        {
            { -0.35f, 1.08f, -0.10f },
            { 0.145f, 0.17f, 0.10f },
            { 0, 0, -12 },
            false, false,
            1.15f, 0.75f
        },
        {
            { 0.35f, 1.08f, -0.10f },
            { 0.145f, 0.17f, 0.10f },
            { 0, 0, 12 },
            false, false,
            1.15f, 0.75f
        },

        // Лапки окрашены в тёплый основной оттенок, чтобы не выглядеть
        // отдельными белыми шариками на боках и спине.
        {
            { -0.32f, -0.54f, 0.28f },
            { 0.15f, 0.14f, 0.20f },
            { 0, 0, 0 },
            false, false,
            1.55f, 0.95f
        },
        {
            { 0.32f, -0.54f, 0.28f },
            { 0.15f, 0.14f, 0.20f },
            { 0, 0, 0 },
            false, false,
            1.55f, 0.95f
        },
        {
            { -0.45f, -0.45f, -0.23f },
            { 0.22f, 0.16f, 0.25f },
            { 0, 0, 0 },
            false, false,
            1.55f, 0.95f
        },
        {
            { 0.45f, -0.45f, -0.23f },
            { 0.22f, 0.16f, 0.25f },
            { 0, 0, 0 },
            false, false,
            1.55f, 0.95f
        }
    };
}

// ============================================================
// 9. МАТРИЦА ТРАНСФОРМАЦИИ
// ============================================================

glm::mat4 getPartMatrix(const FurPart& part)
{
    glm::mat4 model(1.0f);

    model = glm::translate(model, part.position);

    model = glm::rotate(
        model,
        glm::radians(part.rotation.z),
        glm::vec3(0, 0, 1)
    );

    model = glm::rotate(
        model,
        glm::radians(part.rotation.y),
        glm::vec3(0, 1, 0)
    );

    model = glm::rotate(
        model,
        glm::radians(part.rotation.x),
        glm::vec3(1, 0, 0)
    );

    model = glm::scale(model, part.scale);

    return model;
}

// ============================================================
// 10. ПЛОЩАДЬ ПОВЕРХНОСТИ
// ============================================================

float calculateSurfaceArea(glm::vec3 scale)
{
    const float p = 1.6075f;

    float a = scale.x;
    float b = scale.y;
    float c = scale.z;

    float value = (
        std::pow(a * b, p) +
        std::pow(a * c, p) +
        std::pow(b * c, p)
        ) / 3.0f;

    return 4.0f * PI * std::pow(value, 1.0f / p);
}

// ============================================================
// 11. МАСКА ЛИЦА
// ============================================================

// Не размещаем длинные волоски непосредственно
// в областях глаз и носа.

bool isFaceArea(const glm::vec3& normal)
{
    // Оставляем свободными только небольшие зоны непосредственно
    // под глазами и носом. Широкая маска давала заметные проплешины.
    if (normal.z < 0.84f) {
        return false;
    }

    float leftEye =
        std::pow((normal.x + 0.40f) / 0.135f, 2.0f) +
        std::pow((normal.y - 0.25f) / 0.17f, 2.0f);

    float rightEye =
        std::pow((normal.x - 0.40f) / 0.135f, 2.0f) +
        std::pow((normal.y - 0.25f) / 0.17f, 2.0f);

    float nose =
        std::pow(normal.x / 0.16f, 2.0f) +
        std::pow((normal.y + 0.08f) / 0.13f, 2.0f);

    return leftEye < 1.0f ||
        rightEye < 1.0f ||
        nose < 1.0f;
}

// ============================================================
// 12. ДОБАВЛЕНИЕ ТРЕУГОЛЬНИКА
// ============================================================

void addTriangle(
    std::vector<Vertex>& vertices,
    glm::vec3 a,
    glm::vec3 b,
    glm::vec3 c,
    glm::vec3 normal,
    glm::vec3 colorA,
    glm::vec3 colorB,
    glm::vec3 colorC
)
{
    vertices.push_back({ a, normal, colorA });
    vertices.push_back({ b, normal, colorB });
    vertices.push_back({ c, normal, colorC });
}

// ============================================================
// 13. СЕГМЕНТ ВОЛОСКА
// ============================================================

void addHairSegment(
    std::vector<Vertex>& vertices,
    glm::vec3 leftStart,
    glm::vec3 rightStart,
    glm::vec3 leftEnd,
    glm::vec3 rightEnd,
    glm::vec3 normal,
    glm::vec3 startColor,
    glm::vec3 endColor
)
{
    glm::vec3 faceNormal = glm::cross(
        rightStart - leftStart,
        leftEnd - leftStart
    );

    if (glm::length(faceNormal) < 0.000001f) {
        faceNormal = normal;
    }
    else {
        faceNormal = glm::normalize(faceNormal);
        if (glm::dot(faceNormal, normal) < 0.0f) {
            faceNormal = -faceNormal;
        }
    }

    glm::vec3 secondNormal = glm::cross(
        rightEnd - rightStart,
        leftEnd - rightStart
    );

    if (glm::length(secondNormal) < 0.000001f) {
        secondNormal = faceNormal;
    }
    else {
        secondNormal = glm::normalize(secondNormal);
        if (glm::dot(secondNormal, normal) < 0.0f) {
            secondNormal = -secondNormal;
        }
    }

    addTriangle(
        vertices,
        leftStart,
        rightStart,
        leftEnd,
        faceNormal,
        startColor,
        startColor,
        endColor
    );

    addTriangle(
        vertices,
        rightStart,
        rightEnd,
        leftEnd,
        secondNormal,
        startColor,
        endColor,
        endColor
    );
}

// ============================================================
// 14. СОЗДАНИЕ ИЗОГНУТОГО ВОЛОСКА
// ============================================================

void generateOneHair(
    std::vector<Vertex>& vertices,
    glm::vec3 base,
    glm::vec3 normal,
    float length,
    float width,
    glm::vec3 color,
    std::mt19937& rng
)
{
    std::uniform_real_distribution<float> randomValue(
        -1.0f, 1.0f
    );

    glm::vec3 reference =
        std::abs(normal.y) < 0.9f
        ? glm::vec3(0, 1, 0)
        : glm::vec3(1, 0, 0);

    glm::vec3 tangent = glm::normalize(
        glm::cross(reference, normal)
    );

    glm::vec3 bitangent = glm::normalize(
        glm::cross(normal, tangent)
    );

    // Естественный наклон
    glm::vec3 direction = glm::normalize(
        normal * 0.84f +
        glm::vec3(0.0f, -0.10f, 0.0f) +
        tangent * randomValue(rng) * 0.15f +
        bitangent * randomValue(rng) * 0.15f
    );

    // Плавный изгиб
    glm::vec3 bend =
        tangent * randomValue(rng) * length * 0.18f +
        bitangent * randomValue(rng) * length * 0.18f;

    glm::vec3 p0 = base;

    glm::vec3 p1 =
        base +
        direction * length * 0.34f +
        bend * 0.12f;

    glm::vec3 p2 =
        base +
        direction * length * 0.68f +
        bend * 0.58f;

    glm::vec3 p3 =
        base +
        direction * length +
        bend;

    glm::vec3 side = glm::cross(
        direction,
        normal
    );

    if (glm::length(side) < 0.001f) {
        side = tangent;
    }
    else {
        side = glm::normalize(side);
    }

    // Ширина постепенно уменьшается
    glm::vec3 p0L = p0 - side * width;
    glm::vec3 p0R = p0 + side * width;

    glm::vec3 p1L = p1 - side * width * 0.82f;
    glm::vec3 p1R = p1 + side * width * 0.82f;

    glm::vec3 p2L = p2 - side * width * 0.48f;
    glm::vec3 p2R = p2 + side * width * 0.48f;

    glm::vec3 p3L = p3 - side * width * 0.025f;
    glm::vec3 p3R = p3 + side * width * 0.025f;

    glm::vec3 rootColor = glm::clamp(
        color * 0.98f,
        glm::vec3(0.0f),
        glm::vec3(1.0f)
    );

    glm::vec3 middleColor = glm::clamp(
        color * 0.98f,
        glm::vec3(0.0f),
        glm::vec3(1.0f)
    );

    glm::vec3 tipColor = glm::clamp(
        color * 1.035f,
        glm::vec3(0.0f),
        glm::vec3(1.0f)
    );

    // Три сегмента вместо одного прямого
    addHairSegment(
        vertices,
        p0L, p0R,
        p1L, p1R,
        normal,
        rootColor,
        middleColor
    );

    addHairSegment(
        vertices,
        p1L, p1R,
        p2L, p2R,
        normal,
        middleColor,
        tipColor
    );

    addHairSegment(
        vertices,
        p2L, p2R,
        p3L, p3R,
        normal,
        tipColor,
        tipColor
    );
}

// Плавная интерполяция для цветовых масок.
float smoothStep(float edge0, float edge1, float value)
{
    float t = glm::clamp((value - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

// ============================================================
// 15. ГЕНЕРАЦИЯ ОДНОГО СЛОЯ ШЕРСТИ
// ============================================================

void generateFurLayer(
    std::vector<Vertex>& vertices,
    const FurPart& part,
    int count,
    float hairLength,
    float surfaceOffset,
    float hairWidth,
    float colorFactor,
    float phase,
    std::mt19937& rng
)
{
    if (count <= 0) {
        return;
    }

    glm::mat4 model = getPartMatrix(part);

    glm::mat3 normalMatrix = glm::transpose(
        glm::inverse(glm::mat3(model))
    );

    glm::vec3 goldColor = getGoldColor();
    glm::vec3 creamColor = getCreamColor();
    glm::vec3 baseColor = part.cream ? creamColor : goldColor;

    std::uniform_real_distribution<float> randomLength(
        0.88f, 1.12f
    );

    std::uniform_real_distribution<float> randomColor(
        0.94f, 1.06f
    );

    std::uniform_real_distribution<float> randomOffset(
        -0.0015f, 0.0015f
    );

    std::uniform_real_distribution<float> randomAngle(
        -0.035f, 0.035f
    );

    // Распределение точек по поверхности
    for (int i = 0; i < count; ++i) {

        float z =
            1.0f -
            2.0f *
            (static_cast<float>(i) + 0.5f) /
            static_cast<float>(count);

        float angle =
            GOLDEN_ANGLE *
            (static_cast<float>(i) + phase) +
            randomAngle(rng);

        z = glm::clamp(
            z + randomOffset(rng),
            -1.0f,
            1.0f
        );

        float radius = std::sqrt(
            std::max(0.0f, 1.0f - z * z)
        );

        glm::vec3 localNormal(
            radius * std::cos(angle),
            z,
            radius * std::sin(angle)
        );

        // Исключаем области глаз и носа
        if (part.faceMask && isFaceArea(localNormal)) {
            continue;
        }

        glm::vec3 normal = glm::normalize(
            normalMatrix * localNormal
        );

        glm::vec3 base = glm::vec3(
            model * glm::vec4(
                localNormal * surfaceOffset,
                1.0f
            )
        );

        float actualLength =
            hairLength * randomLength(rng);

        float variation = randomColor(rng);

        // На туловище кремовая область является плавной маской
        // на поверхности одной формы, а не отдельной накладкой.
        glm::vec3 localColor = baseColor;
        if (part.bodyPattern && localNormal.z > 0.42f) {
            float ellipseX = localNormal.x / 0.58f;
            float ellipseY = (localNormal.y + 0.38f) / 0.43f;
            float ellipseDistance = std::sqrt(
                ellipseX * ellipseX + ellipseY * ellipseY
            );

            float patchEdge = 1.0f - smoothStep(
                0.78f, 1.12f, ellipseDistance
            );
            float frontFade = smoothStep(
                0.42f, 0.72f, localNormal.z
            );
            float creamBlend = glm::clamp(
                patchEdge * frontFade, 0.0f, 1.0f
            );

            localColor = glm::mix(
                goldColor, creamColor, creamBlend
            );
        }

        glm::vec3 color =
            localColor *
            variation *
            colorFactor;

        color = glm::clamp(
            color,
            glm::vec3(0.0f),
            glm::vec3(1.0f)
        );

        float actualWidth =
            hairWidth * part.widthMultiplier;

        generateOneHair(
            vertices,
            base,
            normal,
            actualLength,
            actualWidth,
            color,
            rng
        );
    }
}

// ============================================================
// 16. ТРЁХСЛОЙНАЯ СИСТЕМА ШЕРСТИ
// ============================================================

std::vector<Vertex> generateFur(
    int density,
    float length
)
{
    std::vector<Vertex> vertices;

    const auto parts = getFurParts();

    float referenceArea =
        calculateSurfaceArea(parts[0].scale);

    std::mt19937 rng(42);

    std::size_t undercoatTotal = 0;
    std::size_t middleTotal = 0;
    std::size_t guardTotal = 0;

    std::cout << "\nСоздание трёх слоёв шерсти..."
        << std::endl;

    for (std::size_t i = 0; i < parts.size(); ++i) {

        const FurPart& part = parts[i];

        float area =
            calculateSurfaceArea(part.scale);

        int baseCount = static_cast<int>(
            std::round(
                density *
                area /
                referenceArea *
                part.densityMultiplier
            )
            );

        baseCount = std::max(baseCount, 300);

        // Слой 1: плотный короткий подшёрсток
        int undercoatCount =
            static_cast<int>(baseCount * 2.35f);

        // Слой 2: промежуточная шерсть
        int middleCount =
            static_cast<int>(baseCount * 1.30f);

        // Слой 3: длинные основные волоски
        int guardCount =
            static_cast<int>(baseCount * 0.50f);

        undercoatTotal += undercoatCount;
        middleTotal += middleCount;
        guardTotal += guardCount;

        float phase =
            static_cast<float>(i) * 0.37f;

        // ----------------------------------------------------
        // СЛОЙ 1
        // ----------------------------------------------------

        generateFurLayer(
            vertices,
            part,
            undercoatCount,
            length * 0.28f,
            1.003f,
            0.0028f,
            0.99f,
            phase,
            rng
        );

        // ----------------------------------------------------
        // СЛОЙ 2
        // ----------------------------------------------------

        generateFurLayer(
            vertices,
            part,
            middleCount,
            length * 0.56f,
            1.008f,
            0.0022f,
            1.01f,
            phase + 0.43f,
            rng
        );

        // ----------------------------------------------------
        // СЛОЙ 3
        // ----------------------------------------------------

        generateFurLayer(
            vertices,
            part,
            guardCount,
            length * 0.92f,
            1.013f,
            0.00175f,
            1.035f,
            phase + 0.86f,
            rng
        );
    }

    std::cout << "\nШерсть успешно создана!"
        << std::endl;

    std::cout << "Подшёрсток: "
        << undercoatTotal << std::endl;

    std::cout << "Промежуточный слой: "
        << middleTotal << std::endl;

    std::cout << "Основные волоски: "
        << guardTotal << std::endl;

    std::cout << "Всего волосков: "
        << undercoatTotal +
        middleTotal +
        guardTotal
        << std::endl;

    std::cout << "Количество вершин: "
        << vertices.size() << std::endl;

    return vertices;
}

// ============================================================
// 17. СОЗДАНИЕ БУФЕРА ШЕРСТИ
// ============================================================

FurMesh createFurMesh(
    const std::vector<Vertex>& vertices
)
{
    FurMesh fur;

    if (vertices.empty()) {
        return fur;
    }

    glGenVertexArrays(1, &fur.VAO);
    glGenBuffers(1, &fur.VBO);

    glBindVertexArray(fur.VAO);

    glBindBuffer(GL_ARRAY_BUFFER, fur.VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, position)
    );
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, normal)
    );
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(
        2, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, color)
    );
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

    fur.vertexCount =
        static_cast<int>(vertices.size());

    return fur;
}

// ============================================================
// 18. ПЕРЕСОЗДАНИЕ ШЕРСТИ
// ============================================================

void rebuildFur()
{
    std::cout << "\nОбновление шерсти..."
        << std::endl;

    std::vector<Vertex> vertices =
        generateFur(
            hairsPerPart,
            furLength
        );

    if (hamsterFur.VAO != 0) {
        glDeleteVertexArrays(
            1,
            &hamsterFur.VAO
        );

        glDeleteBuffers(
            1,
            &hamsterFur.VBO
        );
    }

    hamsterFur = createFurMesh(vertices);

    std::cout << "\nТекущие настройки:"
        << std::endl;

    std::cout << "Плотность: "
        << hairsPerPart << std::endl;

    std::cout << "Длина: "
        << furLength << std::endl;

    std::cout << "Цвет: "
        << furColorMode + 1 << std::endl;

    std::cout << "Обновление завершено!"
        << std::endl;
}

// ============================================================
// 19. ОТРИСОВКА ОДНОЙ ЧАСТИ МОДЕЛИ
// ============================================================

void drawPart(
    glm::vec3 position,
    glm::vec3 scale,
    glm::vec3 color,
    glm::vec3 rotation = glm::vec3(0.0f)
)
{
    glm::mat4 model(1.0f);

    model = glm::translate(model, position);

    model = glm::rotate(
        model,
        glm::radians(rotation.z),
        glm::vec3(0, 0, 1)
    );

    model = glm::rotate(
        model,
        glm::radians(rotation.y),
        glm::vec3(0, 1, 0)
    );

    model = glm::rotate(
        model,
        glm::radians(rotation.x),
        glm::vec3(1, 0, 0)
    );

    model = glm::scale(model, scale);

    glUniformMatrix4fv(
        glGetUniformLocation(shaderProgram, "model"),
        1,
        GL_FALSE,
        glm::value_ptr(model)
    );

    glUniform3fv(
        glGetUniformLocation(shaderProgram, "objectColor"),
        1,
        glm::value_ptr(color)
    );

    glUniform1f(
        glGetUniformLocation(shaderProgram, "materialType"),
        0.0f
    );

    glBindVertexArray(hamsterSphere.VAO);

    glDrawElements(
        GL_TRIANGLES,
        hamsterSphere.indexCount,
        GL_UNSIGNED_INT,
        nullptr
    );

    glBindVertexArray(0);
}

// ============================================================
// 20. ОСНОВНАЯ МОДЕЛЬ ХОМЯКА
// ============================================================

void drawHamsterBase()
{
    glm::vec3 gold = getGoldColor();
    glm::vec3 cream = getCreamColor();

    // Туловище и голова сильнее перекрываются.
    // Одинаковый основной цвет помогает скрыть границу сфер.
    drawPart(
        { 0.0f, 0.0f, 0.0f },
        { 0.76f, 0.79f, 0.66f },
        gold
    );

    drawPart(
        { 0.0f, 0.64f, 0.08f },
        { 0.57f, 0.55f, 0.53f },
        gold
    );

    // Компактные щёки, частично утопленные в голову.
    drawPart(
        { -0.22f, 0.57f, 0.49f },
        { 0.205f, 0.17f, 0.145f },
        cream
    );

    drawPart(
        { 0.22f, 0.57f, 0.49f },
        { 0.205f, 0.17f, 0.145f },
        cream
    );

    // Уши
    drawPart(
        { -0.35f, 1.08f, -0.10f },
        { 0.145f, 0.17f, 0.10f },
        gold,
        { 0, 0, -12 }
    );

    drawPart(
        { 0.35f, 1.08f, -0.10f },
        { 0.145f, 0.17f, 0.10f },
        gold,
        { 0, 0, 12 }
    );

    // Лапки в основном золотистые, чтобы не создавать
    // отдельные светлые пятна на боках и задней части.
    glm::vec3 pawColor = gold * 0.94f;

    drawPart(
        { -0.32f, -0.54f, 0.28f },
        { 0.15f, 0.14f, 0.20f },
        pawColor
    );

    drawPart(
        { 0.32f, -0.54f, 0.28f },
        { 0.15f, 0.14f, 0.20f },
        pawColor
    );

    drawPart(
        { -0.45f, -0.45f, -0.23f },
        { 0.22f, 0.16f, 0.25f },
        pawColor
    );

    drawPart(
        { 0.45f, -0.45f, -0.23f },
        { 0.22f, 0.16f, 0.25f },
        pawColor
    );
}

// ============================================================
// 21. ДЕТАЛИ МОРДОЧКИ
// ============================================================

void drawHamsterDetails()
{
    glm::vec3 cream = getCreamColor();

    const glm::vec3 pink(0.85f, 0.43f, 0.48f);
    const glm::vec3 black(0.018f, 0.014f, 0.012f);
    const glm::vec3 white(1.0f, 1.0f, 1.0f);

    // Небольшая центральная часть мордочки.
    drawPart(
        { 0.0f, 0.57f, 0.585f },
        { 0.115f, 0.095f, 0.060f },
        cream
    );

    // Компактный нос, ближе к поверхности мордочки.
    drawPart(
        { 0.0f, 0.615f, 0.642f },
        { 0.043f, 0.032f, 0.022f },
        pink
    );

    // Глаза немного ниже, чтобы соответствовать новой голове.
    drawPart(
        { -0.215f, 0.79f, 0.555f },
        { 0.060f, 0.078f, 0.041f },
        black
    );

    drawPart(
        { 0.215f, 0.79f, 0.555f },
        { 0.060f, 0.078f, 0.041f },
        black
    );

    // Блики
    drawPart(
        { -0.232f, 0.815f, 0.592f },
        { 0.017f, 0.020f, 0.010f },
        white
    );

    drawPart(
        { 0.198f, 0.815f, 0.592f },
        { 0.017f, 0.020f, 0.010f },
        white
    );

    // Внутренние части ушей
    drawPart(
        { -0.35f, 1.08f, -0.005f },
        { 0.070f, 0.095f, 0.022f },
        pink,
        { 0, 0, -12 }
    );

    drawPart(
        { 0.35f, 1.08f, -0.005f },
        { 0.070f, 0.095f, 0.022f },
        pink,
        { 0, 0, 12 }
    );
}

// ============================================================
// 22. ОТРИСОВКА ШЕРСТИ
// ============================================================

void drawFur()
{
    if (hamsterFur.VAO == 0) {
        return;
    }

    glm::mat4 identity(1.0f);

    glUniformMatrix4fv(
        glGetUniformLocation(shaderProgram, "model"),
        1,
        GL_FALSE,
        glm::value_ptr(identity)
    );

    glUniform3f(
        glGetUniformLocation(shaderProgram, "objectColor"),
        1.0f, 1.0f, 1.0f
    );

    glUniform1f(
        glGetUniformLocation(shaderProgram, "materialType"),
        1.0f
    );

    glBindVertexArray(hamsterFur.VAO);

    glDrawArrays(
        GL_TRIANGLES,
        0,
        hamsterFur.vertexCount
    );

    glBindVertexArray(0);
}

// ============================================================
// 23. УПРАВЛЕНИЕ КЛАВИАТУРОЙ
// ============================================================

void keyCallback(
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
        rebuildFur();
    }
}

// ============================================================
// 24. ВРАЩЕНИЕ МЫШЬЮ
// ============================================================

void mouseButtonCallback(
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

void cursorPositionCallback(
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

// ============================================================
// 25. ПРИБЛИЖЕНИЕ КОЛЁСИКОМ
// ============================================================

void scrollCallback(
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

// ============================================================
// 26. ГЛАВНАЯ ФУНКЦИЯ
// ============================================================

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF8");

    if (!glfwInit()) {
        std::cerr << "Ошибка инициализации GLFW!"
            << std::endl;
        return -1;
    }

    glfwWindowHint(
        GLFW_CONTEXT_VERSION_MAJOR,
        3
    );

    glfwWindowHint(
        GLFW_CONTEXT_VERSION_MINOR,
        3
    );

    glfwWindowHint(
        GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE
    );

    glfwWindowHint(
        GLFW_SAMPLES,
        4
    );

    GLFWwindow* window = glfwCreateWindow(
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        "Fur Hamster",
        nullptr,
        nullptr
    );

    if (!window) {
        std::cerr << "Ошибка создания окна!"
            << std::endl;

        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glfwSetKeyCallback(window, keyCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPositionCallback);
    glfwSetScrollCallback(window, scrollCallback);

    if (!gladLoadGL(
        (GLADloadfunc)glfwGetProcAddress
    )) {
        std::cerr << "Ошибка загрузки OpenGL!"
            << std::endl;

        glfwDestroyWindow(window);
        glfwTerminate();

        return -1;
    }

    // Настройки OpenGL
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);

    glDisable(GL_CULL_FACE);

    // Создание шейдеров
    shaderProgram = createShaderProgram();

    if (shaderProgram == 0) {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // Создание базовой геометрии
    hamsterSphere = createSphere();

    // Генерация шерсти
    rebuildFur();

    std::cout << "========================================"
        << std::endl;

    std::cout << "FUR HAMSTER"
        << std::endl;

    std::cout << "ПУШИСТЫЙ 3D-ХОМЯК НА C++ И OPENGL"
        << std::endl;

    std::cout << "ПРОЦЕДУРНОЕ МОДЕЛИРОВАНИЕ И ТРЕХСЛОЙНАЯ ШЕРСТЬ"
        << std::endl;

    std::cout << "ИНТЕРАКТИВНОЕ УПРАВЛЕНИЕ И МЯГКОЕ ОСВЕЩЕНИЕ"
        << std::endl;

    std::cout << "========================================"
        << std::endl;

    std::cout << "\nУПРАВЛЕНИЕ:"
        << std::endl;

    std::cout << "\nУПРАВЛЕНИЕ:"
        << std::endl;

    std::cout << "Левая кнопка мыши - вращение"
        << std::endl;

    std::cout << "Колёсико мыши - приближение"
        << std::endl;

    std::cout << "+ / - - плотность шерсти"
        << std::endl;

    std::cout << "[ / ] - длина шерсти"
        << std::endl;

    std::cout << "1 - золотисто-кремовая"
        << std::endl;

    std::cout << "2 - коричневая"
        << std::endl;

    std::cout << "3 - серо-белая"
        << std::endl;

    std::cout << "4 - светло-кремовая"
        << std::endl;

    std::cout << "R - сброс настроек"
        << std::endl;

    std::cout << "ESC - выход"
        << std::endl;

    // ========================================================
    // 27. ОСНОВНОЙ ЦИКЛ РЕНДЕРИНГА
    // ========================================================

    while (!glfwWindowShouldClose(window)) {

        int width = 0;
        int height = 0;

        glfwGetFramebufferSize(
            window,
            &width,
            &height
        );

        if (width == 0 || height == 0) {
            glfwPollEvents();
            continue;
        }

        glViewport(0, 0, width, height);

        glClearColor(
            0.82f,
            0.79f,
            0.77f,
            1.0f
        );

        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT
        );

        // Камера
        float yaw = glm::radians(cameraYaw);
        float pitch = glm::radians(cameraPitch);

        glm::vec3 cameraPosition;

        cameraPosition.x =
            cameraDistance *
            std::cos(pitch) *
            std::cos(yaw);

        cameraPosition.y =
            cameraDistance *
            std::sin(pitch) + 0.5f;

        cameraPosition.z =
            cameraDistance *
            std::cos(pitch) *
            std::sin(yaw);

        glm::vec3 target(
            0.0f,
            0.48f,
            0.0f
        );

        glm::mat4 view = glm::lookAt(
            cameraPosition,
            target,
            glm::vec3(0, 1, 0)
        );

        glm::mat4 projection = glm::perspective(
            glm::radians(45.0f),
            static_cast<float>(width) /
            static_cast<float>(height),
            0.1f,
            100.0f
        );

        glUseProgram(shaderProgram);

        glUniformMatrix4fv(
            glGetUniformLocation(shaderProgram, "view"),
            1,
            GL_FALSE,
            glm::value_ptr(view)
        );

        glUniformMatrix4fv(
            glGetUniformLocation(shaderProgram, "projection"),
            1,
            GL_FALSE,
            glm::value_ptr(projection)
        );

        // Основной мягкий источник света: спереди и сверху.
        glUniform3f(
            glGetUniformLocation(shaderProgram, "lightPosition"),
            -3.0f, 4.5f, 4.0f
        );

        // Заполняющий источник с противоположной стороны.
        glUniform3f(
            glGetUniformLocation(shaderProgram, "fillLightPosition"),
            3.5f, 1.8f, 3.0f
        );

        // Контровой свет подчёркивает силуэт и отдельные волоски.
        glUniform3f(
            glGetUniformLocation(shaderProgram, "rimLightPosition"),
            0.0f, 3.5f, -3.5f
        );

        // Положение камеры
        glUniform3fv(
            glGetUniformLocation(
                shaderProgram,
                "viewPosition"
            ),
            1,
            glm::value_ptr(cameraPosition)
        );

        // Сначала тело
        drawHamsterBase();

        // Затем шерсть
        drawFur();

        // В конце глаза, нос и уши
        drawHamsterDetails();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // ========================================================
    // 28. ОСВОБОЖДЕНИЕ РЕСУРСОВ
    // ========================================================

    glDeleteVertexArrays(
        1,
        &hamsterSphere.VAO
    );

    glDeleteBuffers(
        1,
        &hamsterSphere.VBO
    );

    glDeleteBuffers(
        1,
        &hamsterSphere.EBO
    );

    if (hamsterFur.VAO != 0) {
        glDeleteVertexArrays(
            1,
            &hamsterFur.VAO
        );

        glDeleteBuffers(
            1,
            &hamsterFur.VBO
        );
    }

    glDeleteProgram(shaderProgram);

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}

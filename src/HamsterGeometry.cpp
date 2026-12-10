#include "FurHamster.h"
using namespace AppState;


Mesh HamsterGeometry::createSphere(int segments, int rings)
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


std::vector<FurPart> HamsterGeometry::getFurParts()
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


glm::mat4 HamsterGeometry::getPartMatrix(const FurPart& part)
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


float HamsterGeometry::calculateSurfaceArea(glm::vec3 scale)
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


bool HamsterGeometry::isFaceArea(const glm::vec3& normal)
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


void HamsterGeometry::drawPart(
    glm::vec3 position,
    glm::vec3 scale,
    glm::vec3 color,
    glm::vec3 rotation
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


void HamsterGeometry::drawHamsterBase()
{
    glm::vec3 gold = FurGenerator::getGoldColor();
    glm::vec3 cream = FurGenerator::getCreamColor();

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


void HamsterGeometry::drawHamsterDetails()
{
    glm::vec3 cream = FurGenerator::getCreamColor();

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

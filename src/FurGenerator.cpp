#include "FurHamster.h"
using namespace AppState;


glm::vec3 FurGenerator::getGoldColor()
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


glm::vec3 FurGenerator::getCreamColor()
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


void FurGenerator::addTriangle(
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


void FurGenerator::addHairSegment(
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


void FurGenerator::generateOneHair(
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

float FurGenerator::smoothStep(float edge0, float edge1, float value)
{
    float t = glm::clamp((value - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}


void FurGenerator::generateFurLayer(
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

    glm::mat4 model = HamsterGeometry::getPartMatrix(part);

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
        if (part.faceMask && HamsterGeometry::isFaceArea(localNormal)) {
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


std::vector<Vertex> FurGenerator::generateFur(
    int density,
    float length
)
{
    std::vector<Vertex> vertices;

    const auto parts = HamsterGeometry::getFurParts();

    float referenceArea =
        HamsterGeometry::calculateSurfaceArea(parts[0].scale);

    std::mt19937 rng(42);

    std::size_t undercoatTotal = 0;
    std::size_t middleTotal = 0;
    std::size_t guardTotal = 0;

    std::cout << "\nСоздание трёх слоёв шерсти..."
        << std::endl;

    for (std::size_t i = 0; i < parts.size(); ++i) {

        const FurPart& part = parts[i];

        float area =
            HamsterGeometry::calculateSurfaceArea(part.scale);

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

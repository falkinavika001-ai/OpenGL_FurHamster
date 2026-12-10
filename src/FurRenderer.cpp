#include "FurHamster.h"
using namespace AppState;


FurMesh FurRenderer::createFurMesh(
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


void FurRenderer::rebuild()
{
    std::cout << "\nОбновление шерсти..."
        << std::endl;

    std::vector<Vertex> vertices =
        FurGenerator::generateFur(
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


void FurRenderer::draw()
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

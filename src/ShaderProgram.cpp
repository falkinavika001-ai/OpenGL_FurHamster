#include "FurHamster.h"
using namespace AppState;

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




unsigned int ShaderProgram::create()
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

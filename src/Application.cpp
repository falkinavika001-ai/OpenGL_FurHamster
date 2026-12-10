#include "FurHamster.h"
using namespace AppState;


int Application::run()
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

    glfwSetKeyCallback(window, CameraController::keyCallback);
    glfwSetMouseButtonCallback(window, CameraController::mouseButtonCallback);
    glfwSetCursorPosCallback(window, CameraController::cursorPositionCallback);
    glfwSetScrollCallback(window, CameraController::scrollCallback);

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
    shaderProgram = ShaderProgram::create();

    if (shaderProgram == 0) {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // Создание базовой геометрии
    hamsterSphere = HamsterGeometry::createSphere();

    // Генерация шерсти
    FurRenderer::rebuild();

    std::cout << "\n========================================"
        << std::endl;

    std::cout << "ПРОЕКТ FUR HAMSTER"
        << std::endl;

    std::cout << "РЕАЛИЗАЦИЯ МЕТОДА ОТРИСОВКИ ШЕРСТИ"
        << std::endl;

    std::cout << "МОДЕЛЬ: ПУШИСТЫЙ ХОМЯК"
        << std::endl;

    std::cout << "МЕТОД: ТРЁХСЛОЙНАЯ ШЕРСТЬ + ПЛАВНЫЕ ЦВЕТОВЫЕ ПЕРЕХОДЫ + МЯГКОЕ ОСВЕЩЕНИЕ"
        << std::endl;

    std::cout << "========================================"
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
        HamsterGeometry::drawHamsterBase();

        // Затем шерсть
        FurRenderer::draw();

        // В конце глаза, нос и уши
        HamsterGeometry::drawHamsterDetails();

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

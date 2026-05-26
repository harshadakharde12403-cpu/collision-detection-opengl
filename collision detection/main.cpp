



#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "src/cube.h"
#include "src/Pyramid.h"
#include "src/Octahedron.h"

#include <iostream>
#include <vector>
#include <cmath>

// =====================================================
// WINDOW
// =====================================================

void framebuffer_size_callback(
    GLFWwindow* window,
    int width,
    int height)
{
    glViewport(0, 0, width, height);
}

// =====================================================
// SHADERS
// =====================================================

const char* vertexShaderSource = R"(

#version 330 core

layout (location = 0) in vec3 aPos;

uniform mat4 transform;

void main()
{
    gl_Position = transform * vec4(aPos, 1.0);
}

)";

const char* fragmentShaderSource = R"(

#version 330 core

out vec4 FragColor;

uniform vec4 objectColor;

void main()
{
    FragColor = objectColor;
}

)";

// =====================================================
// OBB
// =====================================================

struct OBB
{
    glm::vec3 center;

    glm::vec3 axis[3];

    glm::vec3 halfSize;
};

// =====================================================
// SAT TEST
// =====================================================

bool testAxis(
    glm::vec3 axis,
    OBB a,
    OBB b,
    glm::vec3 distance)
{
    if (glm::length(axis) < 0.0001f)
        return true;

    axis = glm::normalize(axis);

    float aProjection =
        a.halfSize.x * fabs(glm::dot(axis, a.axis[0])) +
        a.halfSize.y * fabs(glm::dot(axis, a.axis[1])) +
        a.halfSize.z * fabs(glm::dot(axis, a.axis[2]));

    float bProjection =
        b.halfSize.x * fabs(glm::dot(axis, b.axis[0])) +
        b.halfSize.y * fabs(glm::dot(axis, b.axis[1])) +
        b.halfSize.z * fabs(glm::dot(axis, b.axis[2]));

    float centerProjection =
        fabs(glm::dot(distance, axis));

    return centerProjection <=
        (aProjection + bProjection);
}

// =====================================================
// OBB COLLISION
// =====================================================

bool checkOBBCollision(OBB a, OBB b)
{
    glm::vec3 distance =
        b.center - a.center;

    std::vector<glm::vec3> axes;

    // 6 local axes

    axes.push_back(a.axis[0]);
    axes.push_back(a.axis[1]);
    axes.push_back(a.axis[2]);

    axes.push_back(b.axis[0]);
    axes.push_back(b.axis[1]);
    axes.push_back(b.axis[2]);

    // 9 cross product axes

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            axes.push_back(
                glm::cross(
                    a.axis[i],
                    b.axis[j]
                )
            );
        }
    }

    // SAT TEST

    for (glm::vec3 axis : axes)
    {
        if (!testAxis(axis, a, b, distance))
        {
            return false;
        }
    }

    return true;
}

// =====================================================
// MAIN
// =====================================================

int main()
{
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);

    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    glfwWindowHint(
        GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window =
        glfwCreateWindow(
            1200,
            800,
            "SAT + OBB Collision",
            NULL,
            NULL);

    if (window == NULL)
    {
        std::cout << "Window Failed\n";

        glfwTerminate();

        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader(
        (GLADloadproc)glfwGetProcAddress))
    {
        return -1;
    }

    glfwSetFramebufferSizeCallback(
        window,
        framebuffer_size_callback);

    glEnable(GL_DEPTH_TEST);

    // =====================================================
    // SHADER
    // =====================================================

    unsigned int vertexShader =
        glCreateShader(GL_VERTEX_SHADER);

    glShaderSource(
        vertexShader,
        1,
        &vertexShaderSource,
        NULL);

    glCompileShader(vertexShader);

    unsigned int fragmentShader =
        glCreateShader(GL_FRAGMENT_SHADER);

    glShaderSource(
        fragmentShader,
        1,
        &fragmentShaderSource,
        NULL);

    glCompileShader(fragmentShader);

    unsigned int shaderProgram =
        glCreateProgram();

    glAttachShader(shaderProgram, vertexShader);

    glAttachShader(shaderProgram, fragmentShader);

    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);

    glDeleteShader(fragmentShader);

    // =====================================================
    // CUBE
    // =====================================================

    unsigned int cubeVAO, cubeVBO;

    glGenVertexArrays(1, &cubeVAO);

    glGenBuffers(1, &cubeVBO);

    glBindVertexArray(cubeVAO);

    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(cubeVertices),
        cubeVertices,
        GL_STATIC_DRAW);

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        (void*)0);

    glEnableVertexAttribArray(0);

    // =====================================================
    // PYRAMID
    // =====================================================

    unsigned int pyramidVAO, pyramidVBO;

    glGenVertexArrays(1, &pyramidVAO);

    glGenBuffers(1, &pyramidVBO);

    glBindVertexArray(pyramidVAO);

    glBindBuffer(GL_ARRAY_BUFFER, pyramidVBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(pyramidVertices),
        pyramidVertices,
        GL_STATIC_DRAW);

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        (void*)0);

    glEnableVertexAttribArray(0);

    // =====================================================
    // OCTAHEDRON
    // =====================================================

    unsigned int octVAO, octVBO;

    glGenVertexArrays(1, &octVAO);

    glGenBuffers(1, &octVBO);

    glBindVertexArray(octVAO);

    glBindBuffer(GL_ARRAY_BUFFER, octVBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(octahedronVertices),
        octahedronVertices,
        GL_STATIC_DRAW);

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        (void*)0);

    glEnableVertexAttribArray(0);

    // =====================================================
    // OBJECT DATA
    // =====================================================

    glm::vec3 positions[] =
    {
        glm::vec3(-4.0f, 0.0f, 0.0f),
        glm::vec3(4.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 4.0f, 0.0f),
        glm::vec3(0.0f,-4.0f, 0.0f)
    };

    glm::vec3 velocities[] =
    {
        glm::vec3(0.01f,  0.0f, 0.0f),
        glm::vec3(-0.01f,  0.0f, 0.0f),
        glm::vec3(0.0f,  -0.01f,0.0f),
        glm::vec3(0.0f,   0.01f,0.0f)
    };

    float rotations[] =
    {
        0.0f,
        0.0f,
        0.0f,
        0.0f
    };

    bool collision[4];

    // =====================================================
    // LOOP
    // =====================================================

    while (!glfwWindowShouldClose(window))
    {
        if (glfwGetKey(window,
            GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, true);
        }

        glPolygonMode(
            GL_FRONT_AND_BACK,
            GL_LINE);

        // RESET COLLISION

        for (int i = 0; i < 4; i++)
        {
            collision[i] = false;
        }

        // MOVE OBJECTS

        for (int i = 0; i < 4; i++)
        {
            positions[i] += velocities[i];

            rotations[i] += 0.5f;
        }

        // =====================================================
        // CREATE OBB
        // =====================================================

        OBB obb[4];

        for (int i = 0; i < 4; i++)
        {
            obb[i].center = positions[i];

            obb[i].halfSize =
                glm::vec3(0.8f);

            float angle =
                glm::radians(rotations[i]);

            glm::mat4 rotation =
                glm::rotate(
                    glm::mat4(1.0f),
                    angle,
                    glm::vec3(0, 1, 0));

            obb[i].axis[0] =
                glm::vec3(
                    rotation *
                    glm::vec4(1, 0, 0, 0));

            obb[i].axis[1] =
                glm::vec3(
                    rotation *
                    glm::vec4(0, 1, 0, 0));

            obb[i].axis[2] =
                glm::vec3(
                    rotation *
                    glm::vec4(0, 0, 1, 0));
        }

        // =====================================================
        // COLLISION
        // =====================================================

        for (int i = 0; i < 4; i++)
        {
            for (int j = i + 1; j < 4; j++)
            {
                if (checkOBBCollision(
                    obb[i],
                    obb[j]))
                {
                    collision[i] = true;

                    collision[j] = true;

                    velocities[i] =
                        -velocities[i];

                    velocities[j] =
                        -velocities[j];

                    std::cout
                        << "COLLISION "
                        << i
                        << " WITH "
                        << j
                        << std::endl;
                }
            }
        }

        // =====================================================
        // CLEAR
        // =====================================================

        glClearColor(
            0.05f,
            0.05f,
            0.08f,
            1.0f);

        glClear(
            GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);

        glm::mat4 view =
            glm::translate(
                glm::mat4(1.0f),
                glm::vec3(0.0f, 0.0f, -12.0f));

        glm::mat4 projection =
            glm::perspective(
                glm::radians(45.0f),
                1200.0f / 800.0f,
                0.1f,
                100.0f);

        // =====================================================
        // DRAW OBJECTS
        // =====================================================

        for (int i = 0; i < 4; i++)
        {
            glm::mat4 model =
                glm::mat4(1.0f);

            model =
                glm::translate(
                    model,
                    positions[i]);

            model =
                glm::rotate(
                    model,
                    glm::radians(rotations[i]),
                    glm::vec3(0, 1, 0));

            glm::mat4 transform =
                projection *
                view *
                model;

            glUniformMatrix4fv(
                glGetUniformLocation(
                    shaderProgram,
                    "transform"),
                1,
                GL_FALSE,
                glm::value_ptr(transform));

            // =========================================
            // COLOR
            // =========================================

            if (collision[i])
            {
                glUniform4f(
                    glGetUniformLocation(
                        shaderProgram,
                        "objectColor"),
                    1.0f,
                    0.0f,
                    0.0f,
                    1.0f);
            }
            else
            {
                if (i == 0)
                {
                    glUniform4f(
                        glGetUniformLocation(
                            shaderProgram,
                            "objectColor"),
                        0.0f,
                        1.0f,
                        0.0f,
                        1.0f);
                }

                if (i == 1)
                {
                    glUniform4f(
                        glGetUniformLocation(
                            shaderProgram,
                            "objectColor"),
                        0.0f,
                        0.5f,
                        1.0f,
                        1.0f);
                }

                if (i == 2)
                {
                    glUniform4f(
                        glGetUniformLocation(
                            shaderProgram,
                            "objectColor"),
                        1.0f,
                        1.0f,
                        0.0f,
                        1.0f);
                }

                if (i == 3)
                {
                    glUniform4f(
                        glGetUniformLocation(
                            shaderProgram,
                            "objectColor"),
                        1.0f,
                        0.5f,
                        0.0f,
                        1.0f);
                }
            }

            // =========================================
            // DRAW SHAPE
            // =========================================

            if (i == 0 || i == 1)
            {
                glBindVertexArray(cubeVAO);

                glDrawArrays(
                    GL_TRIANGLES,
                    0,
                    36);
            }

            if (i == 2)
            {
                glBindVertexArray(pyramidVAO);

                glDrawArrays(
                    GL_TRIANGLES,
                    0,
                    18);
            }

            if (i == 3)
            {
                glBindVertexArray(octVAO);

                glDrawArrays(
                    GL_TRIANGLES,
                    0,
                    24);
            }
        }

        glfwSwapBuffers(window);

        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}

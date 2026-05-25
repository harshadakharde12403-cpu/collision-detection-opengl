
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <vector>
#include <cmath>

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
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

float vertices[] = {

    -0.5f,-0.5f,-0.5f,
     0.5f,-0.5f,-0.5f,
     0.5f, 0.5f,-0.5f,

     0.5f, 0.5f,-0.5f,
    -0.5f, 0.5f,-0.5f,
    -0.5f,-0.5f,-0.5f,

    -0.5f,-0.5f, 0.5f,
     0.5f,-0.5f, 0.5f,
     0.5f, 0.5f, 0.5f,

     0.5f, 0.5f, 0.5f,
    -0.5f, 0.5f, 0.5f,
    -0.5f,-0.5f, 0.5f,

    -0.5f, 0.5f, 0.5f,
    -0.5f, 0.5f,-0.5f,
    -0.5f,-0.5f,-0.5f,

    -0.5f,-0.5f,-0.5f,
    -0.5f,-0.5f, 0.5f,
    -0.5f, 0.5f, 0.5f,

     0.5f, 0.5f, 0.5f,
     0.5f, 0.5f,-0.5f,
     0.5f,-0.5f,-0.5f,

     0.5f,-0.5f,-0.5f,
     0.5f,-0.5f, 0.5f,
     0.5f, 0.5f, 0.5f,

     -0.5f,-0.5f,-0.5f,
      0.5f,-0.5f,-0.5f,
      0.5f,-0.5f, 0.5f,

      0.5f,-0.5f, 0.5f,
     -0.5f,-0.5f, 0.5f,
     -0.5f,-0.5f,-0.5f,

     -0.5f, 0.5f,-0.5f,
      0.5f, 0.5f,-0.5f,
      0.5f, 0.5f, 0.5f,

      0.5f, 0.5f, 0.5f,
     -0.5f, 0.5f, 0.5f,
     -0.5f, 0.5f,-0.5f
};

struct OBB
{
    glm::vec3 center;

    glm::vec3 axis[3];

    glm::vec3 halfSize;
};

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

    float centerProjection = fabs(glm::dot(distance, axis));

    return centerProjection <= (aProjection + bProjection);
}

bool checkOBBCollision(OBB a, OBB b)
{
    glm::vec3 distance = b.center - a.center;

    std::vector<glm::vec3> axes;

    axes.push_back(a.axis[0]);
    axes.push_back(a.axis[1]);
    axes.push_back(a.axis[2]);

    axes.push_back(b.axis[0]);
    axes.push_back(b.axis[1]);
    axes.push_back(b.axis[2]);

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            axes.push_back(
                glm::cross(a.axis[i], b.axis[j])
            );
        }
    }

    for (glm::vec3 axis : axes)
    {
        if (!testAxis(axis, a, b, distance))
        {
            return false;
        }
    }

    return true;
}

int main()
{
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(
        800,
        600,
        "OBB + SAT Collision",
        NULL,
        NULL);

    if (window == NULL)
    {
        std::cout << "Window Failed" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        return -1;
    }

    glfwSetFramebufferSizeCallback(
        window,
        framebuffer_size_callback);

    glEnable(GL_DEPTH_TEST);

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

    unsigned int VAO, VBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertices),
        vertices,
        GL_STATIC_DRAW);

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        (void*)0);

    glEnableVertexAttribArray(0);

    glm::vec3 cubePositions[] =
    {
        glm::vec3(-2.0f, 0.0f, 0.0f),
        glm::vec3(2.0f, 0.0f, 0.0f)
    };

    glm::vec3 cubeVelocities[] =
    {
        glm::vec3(0.003f, 0.0f, 0.0f),
        glm::vec3(-0.001f, 0.0f, 0.0f)
    };

    float cubeRotations[] =
    {
        30.0f,
        -25.0f
    };

    bool collision = false;

    while (!glfwWindowShouldClose(window))
    {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE)
            == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, true);
        }

        collision = false;

        for (int i = 0; i < 2; i++)
        {
            cubePositions[i] += cubeVelocities[i];
        }

        OBB obb[2];

        for (int i = 0; i < 2; i++)
        {
            obb[i].center = cubePositions[i];

            obb[i].halfSize = glm::vec3(0.5f);

            float angle = glm::radians(cubeRotations[i]);

            glm::mat4 rotation = glm::rotate(
                glm::mat4(1.0f),
                angle,
                glm::vec3(0.0f, 1.0f, 0.0f));

            obb[i].axis[0] = glm::vec3(
                rotation * glm::vec4(1, 0, 0, 0));

            obb[i].axis[1] = glm::vec3(
                rotation * glm::vec4(0, 1, 0, 0));

            obb[i].axis[2] = glm::vec3(
                rotation * glm::vec4(0, 0, 1, 0));
        }

      
            if (checkOBBCollision(obb[0], obb[1]))
            {
                collision = true;

                // COLLISION NORMAL
                glm::vec3 collisionNormal =
                    glm::normalize(
                        obb[1].center -
                        obb[0].center
                    );

                // RELATIVE VELOCITY
                glm::vec3 relativeVelocity =
                    cubeVelocities[1] -
                    cubeVelocities[0];

                // VELOCITY ALONG NORMAL
                float velocityAlongNormal =
                    glm::dot(
                        relativeVelocity,
                        collisionNormal
                    );

                // Prevent repeated bounce
                if (velocityAlongNormal < 0.0f)
                {
                    // BOUNCINESS
                    float restitution = 0.8f;

                    // IMPULSE
                    float impulseScalar =
                        -(1.0f + restitution)
                        *
                        velocityAlongNormal
                        / 2.0f;

                    glm::vec3 impulse =
                        impulseScalar *
                        collisionNormal;

                    // APPLY IMPULSE
                    cubeVelocities[0] -= impulse;

                    cubeVelocities[1] += impulse;

                    // POSITION CORRECTION
                    float correction = 0.01f;

                    cubePositions[0] -=
                        collisionNormal * correction;

                    cubePositions[1] +=
                        collisionNormal * correction;
                }

                std::cout
                    << "Physics Collision!"
                    << std::endl;
            }
       

        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);

        glClear(GL_COLOR_BUFFER_BIT |
            GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);

        glm::mat4 view = glm::translate(
            glm::mat4(1.0f),
            glm::vec3(0.0f, 0.0f, -6.0f));

        glm::mat4 projection = glm::perspective(
            glm::radians(45.0f),
            800.0f / 600.0f,
            0.1f,
            100.0f);

        glUniformMatrix4fv(
            glGetUniformLocation(shaderProgram, "view"),
            1,
            GL_FALSE,
            glm::value_ptr(view));

        glUniformMatrix4fv(
            glGetUniformLocation(shaderProgram, "projection"),
            1,
            GL_FALSE,
            glm::value_ptr(projection));

        glBindVertexArray(VAO);

        for (int i = 0; i < 2; i++)
        {
            glm::mat4 model = glm::mat4(1.0f);

            model = glm::translate(
                model,
                cubePositions[i]);

            model = glm::rotate(
                model,
                glm::radians(cubeRotations[i]),
                glm::vec3(0.0f, 1.0f, 0.0f));

            glUniformMatrix4fv(
                glGetUniformLocation(shaderProgram, "model"),
                1,
                GL_FALSE,
                glm::value_ptr(model));

            if (collision)
            {
                glUniform4f(
                    glGetUniformLocation(shaderProgram,
                        "objectColor"),
                    1.0f,
                    0.0f,
                    0.0f,
                    1.0f);
            }
            else
            {
                glUniform4f(
                    glGetUniformLocation(shaderProgram,
                        "objectColor"),
                    0.2f,
                    0.8f,
                    0.3f,
                    1.0f);
            }

            glDrawArrays(GL_TRIANGLES, 0, 36);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}

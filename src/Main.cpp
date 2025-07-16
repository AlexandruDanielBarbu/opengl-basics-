#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <cmath>
#include <filesystem>

#include "../include/Shader.h"
#include "../include/stb_image.h"

#pragma region Global variables

// Frame timers
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// Fragment shader
float mix_value = 0.0f;
float step = 2.5f;

// Camera
float cameraSpeed = 1.0f;
glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

// Mouse
const float sensitivity = 0.1f;
float lastX = 960, lastY = 540;
float pitch, yaw;
bool firstMouseCallback = true;

float mouseZoom = 45.0f;
#pragma endregion


#pragma region Callbacks

void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    if (firstMouseCallback) {
        std::cout << "First Mouse Callback: xpos=" << xpos << ", ypos=" << ypos << std::endl;
        lastX = xpos;
        lastY = ypos;
        firstMouseCallback = false;
    }

    float xOffset = xpos - lastX;
    float yOffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    xOffset *= sensitivity;
    yOffset *= sensitivity;

    yaw    += xOffset;
    pitch  += yOffset;

    if (pitch > 89.0f)
        pitch = 89.0f;

    if (pitch < -89.0f)
        pitch = -89.0f;

    glm::vec3 direction;
    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    direction.y = sin(glm::radians(pitch));
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(direction);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    mouseZoom -= (float)yoffset;
    if (mouseZoom < 1.0f)
        mouseZoom = 1.0f;
    if (mouseZoom > 45.0f)
        mouseZoom = 45.0f;
}
// Process input of the window
void process_input(GLFWwindow* window) {
    float cameraSpeed = 10.0f * deltaTime;

    // If i press ESCAPE key I close the window
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        mix_value += step * deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        mix_value -= step * deltaTime;
    }
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        cameraPos += cameraSpeed * cameraFront;
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        cameraPos -= cameraSpeed * cameraFront;
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    }
}

#pragma endregion

int main() {

#pragma region Window, Viewport and Callback setups

    // Initialize the context
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create window
    GLFWwindow* window = glfwCreateWindow(1920, 1080, "MY First OpenGL Window", NULL, NULL);

    // Window creation error check
    if (window == NULL) {
        std::cerr << "Failed to open the window" << std::endl;
        glfwTerminate();
        return -1;
    }

    // Set my window as current context
    glfwMakeContextCurrent(window);
    
    // Was glad loaded check
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        glfwTerminate();
        return -1;
    }

    // Set the GL viewport
    glViewport(0, 0, 1920, 1080);

    // The callback for the resize of my window
    // Ideally the callback must be set after creating the window and before the render loop!
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    glfwSetCursorPosCallback(window, mouse_callback);

    glfwSetScrollCallback(window, scroll_callback);

#pragma endregion

    // Disable and capture cursor
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Cube vertices 
    float vertices1[] = {
      // |--Vertex Data--|    |--Texture Coordinates--|
         -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
          0.5f, -0.5f, -0.5f, 1.0f, 0.0f,
          0.5f, 0.5f, -0.5f,  1.0f, 1.0f,
          0.5f, 0.5f, -0.5f,  1.0f, 1.0f,
          -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
        0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 1.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
        -0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
        -0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
        -0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
        0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
        0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
        0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
        0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
        0.5f, -0.5f, -0.5f, 1.0f, 1.0f,
        0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
        0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, 1.0f,
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,
        0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 0.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 0.0f,
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f
};
    
    // Cubes locations
    glm::vec3 cubePositions[] = {
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(2.0f, 5.0f, -15.0f),
        glm::vec3(-1.5f, -2.2f, -2.5f),
        glm::vec3(-3.8f, -2.0f, -12.3f),
        glm::vec3(2.4f, -0.4f, -3.5f),
        glm::vec3(-1.7f, 3.0f, -7.5f),
        glm::vec3(1.3f, -2.0f, -2.5f),
        glm::vec3(1.5f, 2.0f, -2.5f),
        glm::vec3(1.5f, 0.2f, -1.5f),
        glm::vec3(-1.3f, 1.0f, -1.5f)
    };

    // I am going to move this one independently
    // Square 2 
    float vertices2[] = {
        // |--Vertex Data--|  |--Color Data--|  |--Texture Coordinates--|
           0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // top right
           0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, // bottom right
          -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, // bottom left
          -0.5f,  0.5f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f // top left
    };

    unsigned int indices[] = {
        0, 1, 2, // first triangle
        2, 3, 0  // second triangle
    };

#pragma region Texture work

    // Texture 1
    unsigned int textureId;
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_set_flip_vertically_on_load(true);

    int width, height, nrChannels;
    unsigned char* data = stbi_load("./textures/triangle_texture.jpg", &width, &height, &nrChannels, 0);

    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cerr << "Failed to load texture" << std::endl;
    }
    
    stbi_image_free(data);

    // Texture 2
    unsigned int textureId2;
    glGenTextures(1, &textureId2);
    glBindTexture(GL_TEXTURE_2D, textureId2);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    int width2, height2, nrChannels2;
    unsigned char* data2 = stbi_load("./textures/Niko_Bellic.png", &width2, &height2, &nrChannels2, 0);

    if (data2) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width2, height2, 0, GL_RGBA, GL_UNSIGNED_BYTE, data2);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cerr << "Failed to load texture of my facial expression" << std::endl;
    }

    stbi_image_free(data2);
#pragma endregion

#pragma region EBO setup

    unsigned int EBO;
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

#pragma endregion

#pragma region Vertex Buffer Object - VBO setup

    unsigned int VBO1;
    glGenBuffers(1, &VBO1);                                                       // 1. Generate VBO
    glBindBuffer(GL_ARRAY_BUFFER, VBO1);                                          // 2. Bind the buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices1), vertices1, GL_STATIC_DRAW);  // 3. Populate the buffer with data

    unsigned int VBO2;
    glGenBuffers(1, &VBO2);
    glBindBuffer(GL_ARRAY_BUFFER, VBO2);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices2), vertices2, GL_STATIC_DRAW);

#pragma endregion

    Shader squareShader("./Shaders/vertexShader.vert", "./Shaders/fragmentShader1.frag");
    Shader squareShader2("./Shaders/vertexShader2.vert", "./Shaders/fragmentShader2.frag");

#pragma region Vertex Array Object - VAO setup

    unsigned int VAO1;
    glGenVertexArrays(1, &VAO1);                                                 // 1. Generate VAO           
    glBindVertexArray(VAO1);                                                     // 2. Bind VAO for initialization
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO1);                                         // 3. Tell VAO to use the VBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);                                  // 4. Tell VAO to use the EBO

    // Tell OpenGL how to read the vertex data
    // Position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Color
    //glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    //glEnableVertexAttribArray(1);

    // Texture UV
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);                                                       // Unbind VAO
    glBindBuffer(GL_ARRAY_BUFFER, 0);                                           // Unbind VBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);                                   // Unbind EBO

    unsigned int VAO2;
    glGenVertexArrays(1, &VAO2);
    glBindVertexArray(VAO2);

    glBindBuffer(GL_ARRAY_BUFFER, VBO2);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

    // Position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Color
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Texture UV
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);                                                       // Unbind VAO
    glBindBuffer(GL_ARRAY_BUFFER, 0);                                           // Unbind VBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);                                   // Unbind EBO

#pragma endregion

    // Wireframe mode
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);


    // Set the texture unit of my shader
    squareShader.use();
    squareShader.setInt("ourTexture", 0);
    squareShader.setInt("ourTexture2", 1);

    // I keep the two images and the mix between them
    squareShader2.use();
    squareShader2.setInt("ourTexture", 0);
    squareShader2.setInt("ourTexture2", 1);

    // Let OpenGL determine the depth of a fragment
    glEnable(GL_DEPTH_TEST);

    int frameCount = 0;
    float accumulatedTime = 0;

    // Render loop
    while (!glfwWindowShouldClose(window)) {
        // Calculate deltaTime
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        frameCount++;
        accumulatedTime += deltaTime;

        if (accumulatedTime > 1.0f) {
            std::cout << (double)frameCount / accumulatedTime << std::endl;
            accumulatedTime = 0.0f;
            frameCount = 0;
        }

        // Input
        process_input(window);


#pragma region Rendering
        
        // 1. Clear screen
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // 2. Use program, bind VAO, draw

        //glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);

        //glm::vec3 cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);
        //glm::vec3 cameraDirection = glm::normalize(cameraPos - cameraTarget);

        //glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
        //glm::vec3 cameraRight = glm::normalize(glm::cross(up, cameraDirection));

        //glm::vec3 cameraUp = glm::cross(cameraDirection, cameraRight);


        // View stays unchanged
        glm::mat4 view;
        // This function does the same thing as mentioned up,
        // however it also builds the two matrix that create the lookAt matrix
        float radius = 10.0f;

        //view = glm::lookAt(
        //    glm::vec3((float)(radius * sin(glfwGetTime())), 0.0f, (float)(radius * cos(glfwGetTime()))),  // camera position
        //    glm::vec3(0.0f, 0.0f, 0.0f),  // target position
        //    glm::vec3(0.0f, 1.0f, 0.0f)   // world up vector (for calculating cameraRight and cameraUp)
        //);

        view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);

        // Projection stays unchanged
        glm::mat4 projection = glm::mat4(1.0f);
        projection = glm::perspective(glm::radians(mouseZoom), 1920.0f / 1080.0f, 0.1f, 100.0f);

        squareShader.use();

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureId);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, textureId2);
        
        squareShader.setFloat("mix_val", mix_value);

        // View matrix uniform
        glad_glUniformMatrix4fv(
            glGetUniformLocation(squareShader.ID, "view"),
            1,
            GL_FALSE,
            glm::value_ptr(view)
        );

        glad_glUniformMatrix4fv(
            glGetUniformLocation(squareShader.ID, "projection"),
            1,
            GL_FALSE,
            glm::value_ptr(projection)
        );

        glBindVertexArray(VAO1);

        for (size_t i = 0; i < 10; i++) {

            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, cubePositions[i]);
            float angle = 20.0f * (i + 1);
            model = glm::rotate(model, glm::radians(angle) * (float)glfwGetTime(), glm::vec3(1.0f, 0.5f, 0.8f));
            
            // Model matrix uniform
            glad_glUniformMatrix4fv(
                glGetUniformLocation(squareShader.ID, "model"),
                1,
                GL_FALSE,
                glm::value_ptr(model)
            );
    
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }


        //glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        //squareShader2.use();
        //glActiveTexture(GL_TEXTURE0);
        //glBindTexture(GL_TEXTURE_2D, textureId);
        //glActiveTexture(GL_TEXTURE1);
        //glBindTexture(GL_TEXTURE_2D, textureId2);
        //
        //// set the mix value
        //squareShader2.setFloat("mix_val", mix_value);
        //
        //// configure the trans matrix
        //glad_glUniformMatrix4fv(
        //    glGetUniformLocation(squareShader2.ID, "transform"),
        //    1,
        //    GL_FALSE,
        //    glm::value_ptr(trans2)
        //);
        //glBindVertexArray(VAO2);
        //glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);


        // 3. Cleanup - unbind VAO
        glBindVertexArray(0);

#pragma endregion

        // Events
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    // Resetting parameters (not needed)
    //glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glfwTerminate();
    return 0;
}
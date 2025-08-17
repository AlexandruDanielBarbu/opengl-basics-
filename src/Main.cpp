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
#include "../include/Camera.h"

#pragma region Global variables

// Frame timers
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// Fragment shader
float mix_value = 0.0f;
float step = 2.5f;

// Camera
Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));

// Mouse
float lastX = 960;
float lastY = 540;
bool firstMouseCallback = true;

// Light
float lightDistance = 1.0f;
float lightDistanceStep = 2.0f;

float shiny = 32;
float shinyStep = 10;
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

    camera.ProcessMouseMovement(xOffset, yOffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}

// Process input of the window
void process_input(GLFWwindow* window) {
    // If i press ESCAPE key I close the window
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime);
    
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        camera.ProcessKeyboard(UP, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        camera.ProcessKeyboard(DOWN, deltaTime);

    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        lightDistance += lightDistanceStep * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        lightDistance -= lightDistanceStep * deltaTime;

    /*if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
        shiny += shinyStep * deltaTime;
        std::cout << "SHINY " << shiny << std::endl;
    }
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
        shiny -= shinyStep * deltaTime;
        std::cout << "SHINY other " << shiny << std::endl;
    }*/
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
        // positions         // normals         // texture coords
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
        0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f,
        0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
        0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f,
        -0.5f, 0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f,
        
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
        0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        
        -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        -0.5f, 0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        -0.5f, -0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        -0.5f, 0.5f, 0.5f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        
        0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f,
        0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
        0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
        
        -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
        0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f,
        0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f,
        -0.5f, -0.5f, 0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f,
        -0.5f, -0.5f, -0.5f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f,
        
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
        0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
        0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
        0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f,
        -0.5f, 0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
        -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f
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

    //unsigned int indices[] = {
    //    0, 1, 2, // first triangle
    //    2, 3, 0  // second triangle
    //};

#pragma region Texture work

    // Loading the crate texture (diffuse map)
    unsigned int crateDiffuseMapTextureID;
    glGenTextures(1, &crateDiffuseMapTextureID);
    glBindTexture(GL_TEXTURE_2D, crateDiffuseMapTextureID);
    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_set_flip_vertically_on_load(true);

    int width, height, nrChannels;
    unsigned char* data = stbi_load("./textures/container2.png", &width, &height, &nrChannels, 0);

    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cerr << "Failed to load crate texture" << std::endl;
    }
    
    stbi_image_free(data);

    // Crate Texture - specular map
    unsigned int crateSpecularMapTextureID;
    glGenTextures(1, &crateSpecularMapTextureID);
    glBindTexture(GL_TEXTURE_2D, crateSpecularMapTextureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    int width2, height2, nrChannels2;
    unsigned char* data2 = stbi_load("./textures/container2_specMap.png", &width2, &height2, &nrChannels2, 0);

    if (data2) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width2, height2, 0, GL_RGBA, GL_UNSIGNED_BYTE, data2);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cerr << "Failed to load texture of specular." << std::endl;
    }

    stbi_image_free(data2);
#pragma endregion

#pragma region EBO setup

    /*unsigned int EBO;
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);*/

#pragma endregion

#pragma region Vertex Buffer Object - VBO setup

    unsigned int VBO1;
    glGenBuffers(1, &VBO1);                                                       // 1. Generate VBO
    glBindBuffer(GL_ARRAY_BUFFER, VBO1);                                          // 2. Bind the buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices1), vertices1, GL_STATIC_DRAW);  // 3. Populate the buffer with data

    /*unsigned int VBO2;
    glGenBuffers(1, &VBO2);
    glBindBuffer(GL_ARRAY_BUFFER, VBO2);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices2), vertices2, GL_STATIC_DRAW);*/

#pragma endregion

    Shader containerShader("./Shaders/lightVS.vert", "./Shaders/lightFS.frag");
    Shader lightShader("./Shaders/sourceLightVS.vert", "./Shaders/sourceLightFS.frag");

#pragma region Vertex Array Object - VAO setup

    unsigned int VAO1;
    glGenVertexArrays(1, &VAO1);                                                 // 1. Generate VAO           
    glBindVertexArray(VAO1);                                                     // 2. Bind VAO for initialization
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO1);                                         // 3. Tell VAO to use the VBO
    //glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);                                  // 4. Tell VAO to use the EBO

    // Tell OpenGL how to read the vertex data
    // Position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Texture UV
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);                                                       // Unbind VAO
    glBindBuffer(GL_ARRAY_BUFFER, 0);                                           // Unbind VBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);                                   // Unbind EBO

    unsigned int lightVAO;
    glGenVertexArrays(1, &lightVAO);
    glBindVertexArray(lightVAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO1);
    //glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

    // Position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Texture UV
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);                                                       // Unbind VAO
    glBindBuffer(GL_ARRAY_BUFFER, 0);                                           // Unbind VBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);                                   // Unbind EBO

#pragma endregion

    // Let OpenGL determine the depth of a fragment
    glEnable(GL_DEPTH_TEST);

    int frameCount = 0;
    float accumulatedTime = 0;

    glm::vec3 lightPosStart(1.0f, 1.0f, 1.0f);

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
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::vec3 lightPos = lightPosStart /** glm::vec3(cos(glfwGetTime()), abs(sin(glfwGetTime())), cos(glfwGetTime())) * lightDistance*/;
        
        // Model
        glm::mat4 model = glm::mat4(1.0);
        model = glm::translate(model, lightPos);
        model = glm::scale(model, glm::vec3(0.2f));

        // View
        glm::mat4 view = camera.GetViewMatrix();
        
        // Projection
        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)1920 / (float)1080, 0.1f, 100.0f);

        lightShader.use();
        lightShader.setMat4("model", model);
        lightShader.setMat4("view", view);
        lightShader.setMat4("projection", projection);
        lightShader.setVec3("lightColor", glm::vec3(1.0f));

        glBindVertexArray(lightVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // Draw containers
        containerShader.use();
        containerShader.setVec3("viewPos", camera.Position);
        
        // In fragment shader i work with vectors that point away from my object, so i expect the negated vector instead
        //containerShader.setVec3("light.direction", -lightPos);
        containerShader.setVec3("light.position", lightPos);
        containerShader.setVec3("light.ambient", glm::vec3(0.2f, 0.2f, 0.2f));
        containerShader.setVec3("light.diffuse", glm::vec3(0.7f, 0.7f, 0.7f));
        containerShader.setVec3("light.specular", glm::vec3(1.0f, 1.0f, 1.0f));

        containerShader.setFloat("light.constant", 1.0f);
        containerShader.setFloat("light.linear", 0.09f);
        containerShader.setFloat("light.quadratic", 0.032f);

        // gold material
        containerShader.setInt("material.diffuse", 0);
        containerShader.setInt("material.specular", 1);
        containerShader.setFloat("material.shininess", 4);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, crateDiffuseMapTextureID);

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, crateSpecularMapTextureID);

        containerShader.setMat4("view", view);
        containerShader.setMat4("projection", projection);

        glBindVertexArray(VAO1);
        
        for (int i = 0; i < 10; i++) {
            model = glm::mat4(1.0f);
            model = glm::translate(model, cubePositions[i]);
            float angle = 20.0f * i;
            model = glm::rotate(model, glm::radians(angle), glm::vec3(1.0f, 0.3f, 0.5f));

            containerShader.setMat4("model", model);

            glDrawArrays(GL_TRIANGLES, 0, 36);
        }
        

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
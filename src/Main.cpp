#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <cmath>
#include <filesystem>

#include "../include/Shader.h"

#pragma region Callbacks

void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
    glViewport(0, 0, width, height);
}

// Process input of the window
void process_input(GLFWwindow* window) {
    // If i press ESCAPE key I close the window
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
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

#pragma endregion

    // Triangle 1
    float vertices1[] = {
      //|--Vertex Data--| |--Color Data--|
        0.5f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
        0.5f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f
    };
    
    // Triangle 2
    float vertices2[]{
      //|--Vertex Data--|   |--Color Data--|
        -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 0.0f,
         0.0f, -0.5f, 0.0f, 0.0f, 0.0f, 0.0f,
        -0.5f,  0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    };

    //unsigned int indices[] = {
    //    0, 1, 2, // first triangle
    //    3, 4, 5 // second triangle
    //};

#pragma region EBO setup

    //unsigned int EBO;
    //glGenBuffers(1, &EBO);
    //glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    //glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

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

    Shader triangleShader("./Shaders/vertexShader.vert", "./Shaders/fragmentShader1.frag");
    Shader triangleShader2("./Shaders/vertexShader2.vert", "./Shaders/fragmentShader2.frag");

#pragma region Vertex Array Object - VAO setup

    unsigned int VAO1;
    glGenVertexArrays(1, &VAO1);                                                 // 1. Generate VAO           
    glBindVertexArray(VAO1);                                                     // 2. Bind VAO for initialization
    
    glBindBuffer(GL_ARRAY_BUFFER, VBO1);                                         // 3. Tell VAO to use the VBO
    //glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);                                 // 4. Tell VAO to use the EBO

    // Tell OpenGL how to read the vertex data
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);                                                       // Unbind VAO
    glBindBuffer(GL_ARRAY_BUFFER, 0);                                           // Unbind VBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);                                   // Unbind EBO

    // Second Triangle VAO setup
    unsigned int VAO2;
    glGenVertexArrays(1, &VAO2);
    glBindVertexArray(VAO2);

    glBindBuffer(GL_ARRAY_BUFFER, VBO2);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

#pragma endregion

    // Wireframe mode
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    // Render loop
    while (!glfwWindowShouldClose(window)) {
        // Input
        process_input(window);


#pragma region Rendering
        
        // 1. Clear screen
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // 2. Use program, bind VAO, draw
        
        // Render first triangle
        triangleShader.use();
        glBindVertexArray(VAO1);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        // Render the second triangle
        float timeValue = glfwGetTime();
        float greenChannel = (sin(timeValue) / 2.0f) + 0.5f;
        
        triangleShader2.use();
        glUniform4f(
            glGetUniformLocation(triangleShader2.ID, "ourColor"),
            0.0f, greenChannel, 0.0f, 1.0f
        );
        triangleShader2.setFloat("xOffset", 0.7f);

        glBindVertexArray(VAO2);
        glDrawArrays(GL_TRIANGLES, 0, 3);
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
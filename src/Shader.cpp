#include "../include/Shader.h"

#include <glad/glad.h>
#include <fstream>
#include <sstream>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


Shader::Shader(const char* vertexShader, const char* fragmentShader) {
    // Here i will store my code
    std::string vertexShaderCode;
    std::string fragmentShaderCode;

    // From these files i will  extract the code
    std::ifstream vertexShaderFile;
    std::ifstream fragmentShaderFile;

    // Make sure the streams can throw exeptions
    vertexShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    fragmentShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

    try {
        // Open my files
        vertexShaderFile.open(vertexShader);
        fragmentShaderFile.open(fragmentShader);

        // Read file content into these stringstreams
        std::stringstream vertexShaderStream;
        std::stringstream fragmentShaderStream;

        vertexShaderStream << vertexShaderFile.rdbuf();
        fragmentShaderStream << fragmentShaderFile.rdbuf();

        // Close the files now
        vertexShaderFile.close();
        fragmentShaderFile.close();

        // Store the code
        vertexShaderCode = vertexShaderStream.str();
        fragmentShaderCode = fragmentShaderStream.str();
    } catch (std::ifstream::failure e) {
        std::cerr << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << std::endl;
    }

    const char* vShaderCode = vertexShaderCode.c_str();
    const char* fShaderCode = fragmentShaderCode.c_str();

    int success;
    char infoLog[512];

    // Vertex shader
    unsigned int vShader;
    vShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vShader, 1, &vShaderCode, NULL);
    glCompileShader(vShader);

    // Test if vertex shader compiled successfully
    glGetShaderiv(vShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vShader, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n"
            << infoLog << std::endl;
    }

    // Fragment shader of triangle
    unsigned int fShader;
    fShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fShader, 1, &fShaderCode, NULL);
    glCompileShader(fShader);

    // Compilation check for fragment shader
    glGetShaderiv(fShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fShader, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n"
            << infoLog << std::endl;
    }

    // Shader Program - declaration and linking
    ID = glCreateProgram();
    glAttachShader(ID, vShader);
    glAttachShader(ID, fShader);
    glLinkProgram(ID);

    glGetProgramiv(ID, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(ID, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n"
            << infoLog << std::endl;
    }

    // After linking the two shaders deletion is fine
    glDeleteShader(vShader);
    glDeleteShader(fShader);
}

void Shader::use() {
    glUseProgram(ID);
}

void Shader::setBool(const std::string& name, const bool value) const {
    glUniform1i(
        glGetUniformLocation(ID, name.c_str()),
        (int)value
    );
}

void Shader::setInt(const std::string& name, const int value) const {
    glUniform1i(
        glGetUniformLocation(ID, name.c_str()),
        value
    );
}

void Shader::setFloat(const std::string& name, const float value) const {
    glUniform1f(
        glGetUniformLocation(ID, name.c_str()),
        value
    );
}

void Shader::setMat4(const std::string& name, const glm::mat4& value) const {
    glad_glUniformMatrix4fv(
        glGetUniformLocation(ID, name.c_str()),
        1,
        GL_FALSE,
        glm::value_ptr(value)
    );
}

void Shader::setVec3(const std::string& name, const glm::vec3& value) const {
    glUniform3fv(
        glGetUniformLocation(ID, name.c_str()),
        1,
        glm::value_ptr(value)
    );
}

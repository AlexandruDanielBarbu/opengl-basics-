#pragma once

#include <string>

class Shader {
public:
	unsigned int ID;

	Shader(const char *vertexShader, const char* fragmentShader);
	
	void use();
	
	void setBool(const std::string& name, const bool value) const;
	void setInt(const std::string& name, const int value) const;
	void setFloat(const std::string& name, const float value) const;
};

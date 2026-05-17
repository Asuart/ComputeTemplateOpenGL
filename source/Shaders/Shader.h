#pragma once
#include "ShaderBase.h"

class Shader : public ShaderBase {
public:
    Shader(GLuint id = 0);

	void BindTexture(const std::string& name, GLuint id, GLuint index) const;
};

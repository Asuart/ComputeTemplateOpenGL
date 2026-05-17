#include "Shader.h"

Shader::Shader(GLuint id) :
	ShaderBase(id) {}

void Shader::BindTexture(const std::string& name, GLuint id, GLuint index) const {
	glActiveTexture(GL_TEXTURE0 + index);
	glBindTexture(GL_TEXTURE_2D, id);
	SetUniform1i(name, index);
}

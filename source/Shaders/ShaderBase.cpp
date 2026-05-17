#include "ShaderBase.h"

ShaderBase::ShaderBase(GLuint id) :
	m_id(id) {}


void ShaderBase::Bind() {
	glUseProgram(m_id);
}

void ShaderBase::Unbind() {
	glUseProgram(0);
}

void ShaderBase::SetUniform1i(const std::string& name, int32_t value) const {
	GLuint loc = glGetUniformLocation(m_id, name.c_str());
	glUniform1i(loc, value);
}

void ShaderBase::SetUniform1ui(const std::string& name, uint32_t value) const {
	GLuint loc = glGetUniformLocation(m_id, name.c_str());
	glUniform1ui(loc, value);
}

void ShaderBase::SetUniform2i(const std::string& name, glm::ivec2 v) const {
	GLuint loc = glGetUniformLocation(m_id, name.c_str());
	glUniform2i(loc, v.x, v.y);
}

void ShaderBase::SetUniform1iv(const std::string& name, GLint* start, int32_t count) const {
	GLuint loc = glGetUniformLocation(m_id, name.c_str());
	glUniform1iv(loc, count, start);
}

void ShaderBase::SetUniform1f(const std::string& name, float value) const {
	GLuint loc = glGetUniformLocation(m_id, name.c_str());
	glUniform1f(loc, value);
}

void ShaderBase::SetUniform1fv(const std::string& name, GLfloat* start, int32_t count) const {
	GLuint loc = glGetUniformLocation(m_id, name.c_str());
	glUniform1fv(loc, count, start);
}

void ShaderBase::SetUniform2f(const std::string& name, glm::vec2 v) const {
	GLuint loc = glGetUniformLocation(m_id, name.c_str());
	glUniform2f(loc, v.x, v.y);
}

void ShaderBase::SetUniform2fv(const std::string& name, const GLfloat* start, int32_t count) const {
	GLuint loc = glGetUniformLocation(m_id, name.c_str());
	glUniform2fv(loc, count, start);
}

void ShaderBase::SetUniform3f(const std::string& name, glm::vec3 v) const {
	GLuint loc = glGetUniformLocation(m_id, name.c_str());
	glUniform3f(loc, v.x, v.y, v.z);
}

void ShaderBase::SetUniform3fv(const std::string& name, const GLfloat* start, int32_t count) const {
	GLuint loc = glGetUniformLocation(m_id, name.c_str());
	glUniform3fv(loc, count, start);
}

void ShaderBase::SetUniform4f(const std::string& name, glm::vec4 v) const {
	GLuint loc = glGetUniformLocation(m_id, name.c_str());
	glUniform4f(loc, v.x, v.y, v.z, v.w);
}

void ShaderBase::SetUniform4fv(const std::string& name, const GLfloat* start, int32_t count) const {
	GLuint loc = glGetUniformLocation(m_id, name.c_str());
	glUniform4fv(loc, count, start);
}

void ShaderBase::SetUniformMat3f(const std::string& name, const glm::mat3& m, GLboolean transpose) const {
	GLuint loc = glGetUniformLocation(m_id, name.c_str());
	glUniformMatrix3fv(loc, 1, transpose, &m[0][0]);
}

void ShaderBase::SetUniformMat3fv(const std::string& name, const float* start, int32_t count, GLboolean transpose) const {
	GLuint loc = glGetUniformLocation(m_id, name.c_str());
	glUniformMatrix3fv(loc, count, transpose, start);
}

void ShaderBase::SetUniformMat4f(const std::string& name, const glm::mat4& m, GLboolean transpose) const {
	GLuint loc = glGetUniformLocation(m_id, name.c_str());
	glUniformMatrix4fv(loc, 1, transpose, &m[0][0]);
}

void ShaderBase::SetUniformMat4fv(const std::string& name, const float* start, int32_t count, GLboolean transpose) const {
	GLuint loc = glGetUniformLocation(m_id, name.c_str());
	glUniformMatrix4fv(loc, count, transpose, start);
}

#pragma once
#include <string>
#include <glad/glad.h>
#include <glm/glm.hpp>

class ShaderBase {
protected:
	GLuint m_id;

	ShaderBase(GLuint id);

public:
	void Bind();
	void Unbind();

	virtual void SetUniform1i(const std::string& name, int32_t value) const;
	virtual void SetUniform1ui(const std::string& name, uint32_t value) const;
	virtual void SetUniform2i(const std::string& name, glm::ivec2 v) const;
	virtual void SetUniform1iv(const std::string& name, int32_t* data, int32_t count) const;
	virtual void SetUniform1f(const std::string& name, float value) const;
	virtual void SetUniform1fv(const std::string& name, float* data, int32_t count) const;
	virtual void SetUniform2f(const std::string& name, glm::vec2 v) const;
	virtual void SetUniform2fv(const std::string& name, const GLfloat* start, int32_t count) const;
	virtual void SetUniform3f(const std::string& name, glm::vec3 v) const;
	virtual void SetUniform3fv(const std::string& name, const GLfloat* start, int32_t count) const;
	virtual void SetUniform4f(const std::string& name, glm::vec4 v) const;
	virtual void SetUniform4fv(const std::string& name, const GLfloat* start, int32_t count) const;
	virtual void SetUniformMat3f(const std::string& name, const glm::mat3& m, GLboolean transpose = GL_FALSE) const;
	virtual void SetUniformMat3fv(const std::string& name, const float* start, int32_t count, GLboolean transpose = GL_FALSE) const;
	virtual void SetUniformMat4f(const std::string& name, const glm::mat4& m, GLboolean transpose = GL_FALSE) const;
	virtual void SetUniformMat4fv(const std::string& name, const float* start, int32_t count, GLboolean transpose = GL_FALSE) const;
};
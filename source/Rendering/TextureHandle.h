#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>

class TextureHandle {
public:
	TextureHandle(GLuint id = 0, glm::ivec2 resolution = { 0, 0 });

	GLuint GetID() const;
	glm::ivec2 GetResolution() const;

protected:
	GLuint m_id;
	glm::ivec2 m_resolution;
};

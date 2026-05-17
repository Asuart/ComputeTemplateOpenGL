#include "TextureHandle.h"

TextureHandle::TextureHandle(GLuint id, glm::ivec2 resolution) :
	m_id(id), m_resolution(resolution) {}

GLuint TextureHandle::GetID() const {
	return m_id;
}

glm::ivec2 TextureHandle::GetResolution() const {
	return m_resolution;
}

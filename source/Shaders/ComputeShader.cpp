#include "ComputeShader.h"

ComputeShader::ComputeShader(GLuint id) :
	ShaderBase(id) {}

void ComputeShader::Dispatch(int32_t x, int32_t y, int32_t z) {
	glDispatchCompute(x, y, z);
}

void ComputeShader::BindTexture(GLuint id, int32_t index) {
	glBindImageTexture(index, id, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA32F);
}

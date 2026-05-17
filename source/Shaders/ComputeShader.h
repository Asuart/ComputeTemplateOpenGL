#pragma once
#include "ShaderBase.h"

class ComputeShader : public ShaderBase {
public:
    ComputeShader(GLuint id = 0);
    
    void Dispatch(int32_t x = 1, int32_t y = 1, int32_t z = 1);

    void BindTexture(GLuint id, int32_t index);
};

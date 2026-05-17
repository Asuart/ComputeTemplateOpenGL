#pragma once

#include "Shader.h"
#include "ComputeShader.h"

class ShaderCompiler {
public:
    static Shader CompileShader(const char* vertexShaderSource, const char* framgentShaderSource, const char* geometryShaderSource = nullptr);
    static ComputeShader CompileComputeShader(const char* computeShaderSource);
};

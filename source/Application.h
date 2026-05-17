#pragma once
#include "Window/MainWindow.h"
#include "Rendering/TextureHandle.h"
#include "Shaders/ComputeShader.h"

class Application : public MainWindow {
public:
	Application(const std::string& name, glm::ivec2 resolution);

protected:
	TextureHandle m_texture;
	ComputeShader m_program;

	void Init() override;
	void Step() override;
};
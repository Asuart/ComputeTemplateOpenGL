#include "Application.h"

#include "Window/WindowUI.h"
#include "Window/DemoElement.h"
#include "Window/TextureDisplayElement.h"
#include "Shaders/ShaderCompiler.h"
#include "Utils/FileReader.h"
#include "Config.h"

Application::Application(const std::string& name, glm::ivec2 resolution) :
	MainWindow(name, resolution) {}

void Application::Init() {
	GLuint textureID;
	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_2D, textureID);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, m_resolution.x, m_resolution.y, 0, GL_RGBA, GL_FLOAT, nullptr);
	glBindTexture(GL_TEXTURE_2D, 0);

	m_texture = TextureHandle(textureID, m_resolution);

	m_program = ShaderCompiler::CompileComputeShader(
		FileReader::ReadFileAsString(Config::ExpandPathToResources("/shaders/ExampleComputeShader.glsl")).c_str()
	);

	m_ui->AddElement(new TextureDisplayElement(m_texture));
	m_ui->AddElement(new DemoElement());
}

void Application::Step() {
	m_program.Bind();
	m_program.BindTexture(m_texture.GetID(), 0);
	int workGroupsX = (m_texture.GetResolution().x + 7) / 8;
	int workGroupsY = (m_texture.GetResolution().y + 7) / 8;
	m_program.Dispatch(workGroupsX, workGroupsY, 1);
	m_program.Unbind();

	glMemoryBarrier(GL_ALL_BARRIER_BITS);
}

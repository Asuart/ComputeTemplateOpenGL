#include "TextureDisplayElement.h"

#include <imgui.h>
#include <string>
#include <memory>

#include "WindowUI.h"
#include "Shaders/ShaderCompiler.h"
#include "Utils/FileReader.h"
#include "Config.h"

TextureDisplayElement::TextureDisplayElement(TextureHandle texture) :
	m_frameBuffer({ 1280, 720 }), m_targetTexture(texture) {
	m_shader = ShaderCompiler::CompileShader(
		FileReader::ReadFileAsString(Config::ExpandPathToResources("/shaders/TextureViewerQuadVertexShader.glsl")).c_str(),
		FileReader::ReadFileAsString(Config::ExpandPathToResources("/shaders/TextureViewerQuadFragmentShader.glsl")).c_str()
	);
}

void TextureDisplayElement::Draw() {
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
	if (ImGui::Begin((std::string("Texture View##")).c_str())) {
		if (ImGui::IsWindowFocused()) {}

		ImVec2 viewportResolution = ImGui::GetContentRegionAvail();
		ImGui::SetNextWindowSize(viewportResolution);
		glm::ivec2 glmViewportResolution = { viewportResolution.x, viewportResolution.y };
		m_frameBuffer.Resize(glmViewportResolution);

		GLint originalViewport[4];
		glGetIntegerv(GL_VIEWPORT, originalViewport);

		m_frameBuffer.Bind();
		m_frameBuffer.ResizeViewport();
		m_frameBuffer.Clear();

		glm::vec2 pos(0.0f, 0.0f), size(1.0f, 1.0f);
		float textureAspect = m_targetTexture.GetResolution().x / m_targetTexture.GetResolution().y;
		float viewportAspect = viewportResolution.x / viewportResolution.y;
		if (viewportAspect > textureAspect) {
			size.x = textureAspect / viewportAspect;
			pos.x = (1.0f - size.x) * 0.5f;
		}
		else {
			size.y = viewportAspect / textureAspect;
			pos.y = (1.0f - size.y) * 0.5f;
		}
		m_shader.Bind();
		m_shader.SetUniform2f("uPos", pos);
		m_shader.SetUniform2f("uSize", size);
		m_shader.BindTexture("ourTexture", m_targetTexture.GetID(), 2);
		glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
		m_shader.Unbind();

		m_frameBuffer.Unbind();

		glViewport(originalViewport[0], originalViewport[1], originalViewport[2], originalViewport[3]);

		ImGui::Image((void*)(uint64_t)m_frameBuffer.GetColorHandle(), viewportResolution, { 0.0, 1.0 }, { 1.0, 0.0 });
	}
	ImGui::End();
	ImGui::PopStyleVar();
}

void TextureDisplayElement::SetTexture(TextureHandle texture) {
	m_targetTexture = texture;
}

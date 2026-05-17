#pragma once
#include "UIElement.h"
#include "Rendering/FrameBuffer.h"
#include "Rendering/TextureHandle.h"
#include "Shaders/Shader.h"

class WindowUI;

class TextureDisplayElement : public UIElement {
public:
	TextureDisplayElement(TextureHandle texture);

	void Draw() override;

	void SetTexture(TextureHandle texture);

protected:
	FrameBuffer m_frameBuffer;
	TextureHandle m_targetTexture;
	Shader m_shader;
};

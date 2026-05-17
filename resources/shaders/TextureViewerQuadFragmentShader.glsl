#version 330 core

in vec2 fTexCoord;

out vec4 color;

uniform sampler2D ourTexture;

void main() {
	vec4 pixel = texture(ourTexture, fTexCoord);
	color = vec4(0.f, 0.0f, 0.0f, 1.0f);
	if (pixel.a < 0.1) {
		discard;
	}
	else color = vec4(pixel.rgb, 1.0f);
}

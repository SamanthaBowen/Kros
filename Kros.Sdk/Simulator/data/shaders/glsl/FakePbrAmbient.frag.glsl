#version 150

uniform sampler2D texAmbientOcclusion;
uniform sampler2D texColor;
uniform vec4 lightAmbient;

in vec2 tex0Uv;
in vec2 tex1Uv;

out vec4 color;

void main()
{
	vec4 surfaceAmbientOcclusion = texture(texAmbientOcclusion, tex0Uv).rgba;
	vec4 surfaceColor = texture(texColor, tex1Uv).rgba;

	color = (lightAmbient * surfaceColor) * surfaceAmbientOcclusion;
}

#version 150

uniform sampler2D tex0;

in vec2 uv;
in vec4 color;

out vec4 outColor;

// From Clip Shader
bool GetIsClipped();

void main()
{
	if (GetIsClipped())
		discard;
	
	outColor = color.rgba * texture(tex0, uv).rgba;
	
	if (outColor.a < 0.5)
		discard;
}

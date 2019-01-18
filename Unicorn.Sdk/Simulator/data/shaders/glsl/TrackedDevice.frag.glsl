#version 150

uniform sampler2D tex0;

in vec2 uv;

out vec4 color;

// From Clip Shader
bool GetIsClipped();

void main()
{
	if (GetIsClipped())
		discard;
	
	color = texture(tex0, uv).rgba;
}

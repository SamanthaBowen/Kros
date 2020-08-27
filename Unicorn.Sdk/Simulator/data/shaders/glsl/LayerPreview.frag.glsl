#version 150

uniform sampler2D tex0;

in vec2 tex0uv;

out vec4 color;

// From Clip Shader
bool GetIsClipped();

void main()
{
	if (GetIsClipped())
		discard;
	
	color = texture(tex0, tex0uv).rgba;
}

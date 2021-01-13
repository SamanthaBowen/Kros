#version 150

uniform float viewportWidth;
uniform float viewportHeight;
uniform sampler2D tex0;

out vec4 color;

// From Clip Shader
bool GetIsClipped();

void main()
{
	if (GetIsClipped())
		discard;
	
	color = texture(tex0, vec2(gl_FragCoord.x / viewportWidth, gl_FragCoord.y / viewportHeight)).rgba;
}

#version 150

uniform mat4 wvp; 

in vec4 vertex;
in vec2 uv0;
in vec4 colour;

out vec2 uv;
out vec4 color;

// From Clip Shader
void SetClipDistances(vec4 outPosition);

void main()
{
	gl_Position = wvp * vertex;
	uv = uv0;
	color = colour;
	
	SetClipDistances(gl_Position);
}

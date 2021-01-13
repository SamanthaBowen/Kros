#version 150

uniform mat4 wvp;
uniform mat4 tex0mat;

in vec4 vertex;

// From Clip Shader
void SetClipDistances(vec4 outPosition);

void main()
{
	gl_Position = wvp * vertex;
	
	SetClipDistances(gl_Position);
}

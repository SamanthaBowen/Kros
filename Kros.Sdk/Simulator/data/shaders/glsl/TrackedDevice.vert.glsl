#version 150

uniform mat4 wvp; 

in vec4 vertex;
in vec3 normal;
in vec2 uv0;

out vec2 uv;

// From Clip Shader
void SetClipDistances(vec4 outPosition);

void main()
{
	gl_Position = wvp * vertex;
	uv = uv0;
	
	SetClipDistances(gl_Position);
}

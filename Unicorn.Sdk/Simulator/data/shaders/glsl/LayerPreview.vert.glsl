#version 150

uniform mat4 wvp;
uniform mat4 tex0mat;

in vec4 vertex;

out vec2 tex0uv;

// From Clip Shader
void SetClipDistances(vec4 outPosition);

void main()
{
	gl_Position = wvp * vertex;
	tex0uv = (tex0mat * vec4(gl_Position / gl_Position.z, 0.0, 1.0)).xy;
	
	SetClipDistances(gl_Position);
}

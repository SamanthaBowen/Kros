#version 150

uniform mat4 wvp;
uniform mat4 texAmbientMat;

in vec4 vertex;
in vec2 uv0;

out vec2 texAmbientUv;

// From Clip Shader
void SetClipDistances(vec4 outPosition);

void main()
{
	gl_Position = wvp * vertex;
	texAmbientUv = (texAmbientMat * vec4(uv0, 0.0, 1.0)).xy;
	
	SetClipDistances(gl_Position);
}

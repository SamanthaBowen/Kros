#version 150

uniform mat4 wvp;
uniform mat4 texEmissiveMat;
uniform mat4 texAmbientMat;

in vec4 vertex;
in vec2 uv0;

out vec2 texEmissiveUv;
out vec2 texAmbientUv;

// From Clip Shader
void SetClipDistances(vec4 outPosition);

void main()
{
	gl_Position = wvp * vertex;
	texEmissiveUv = (texEmissiveMat * vec4(uv0, 0.0, 1.0)).xy;
	texAmbientUv = (texAmbientMat * vec4(uv0, 0.0, 1.0)).xy;
	
	SetClipDistances(gl_Position);
}

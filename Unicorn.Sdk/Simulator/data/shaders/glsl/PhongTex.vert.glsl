#version 150

uniform mat4 wvp;
uniform mat4 wv;
uniform mat4 texNormalMat;
uniform mat4 texDiffuseMat;
uniform mat4 texSpecularColorMat;

in vec4 vertex;
in vec2 uv0;

out vec4 fragPosition;
out vec2 texNormalUv;
out vec2 texDiffuseUv;
out vec2 texSpecularColorUv;

// From Clip Shader
void SetClipDistances(vec4 outPosition);

void main()
{
	gl_Position = wvp * vertex;
	fragPosition = wv * vertex;
	texNormalUv = (texNormalMat * vec4(uv0, 0.0, 1.0)).xy;
	texDiffuseUv = (texDiffuseMat * vec4(uv0, 0.0, 1.0)).xy;
	texSpecularColorUv = (texSpecularColorMat * vec4(uv0, 0.0, 1.0)).xy;
	
	SetClipDistances(gl_Position);
}

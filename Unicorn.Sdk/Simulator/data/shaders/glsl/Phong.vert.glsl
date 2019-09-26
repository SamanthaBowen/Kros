#version 150

uniform mat4 wvp;
uniform mat4 wv;
uniform mat4 normalMatrix;

in vec4 vertex;
in vec4 normal;

out vec4 fragPosition;
out vec4 fragNormal;

// From Clip Shader
void SetClipDistances(vec4 outPosition);

void main()
{
	gl_Position = wvp * vertex;
	fragPosition = wv * vertex;
	fragNormal = normalize(normalMatrix * normal);
	
	SetClipDistances(gl_Position);
}

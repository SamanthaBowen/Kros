#version 150

uniform vec4 surfaceEmissive;
uniform vec4 surfaceAmbient;
uniform vec4 lightAmbient;

out vec4 color;

// From Clip Shader
bool GetIsClipped();

void main()
{
	if (GetIsClipped())
		discard;
	
	color = surfaceEmissive + lightAmbient * surfaceAmbient;
}

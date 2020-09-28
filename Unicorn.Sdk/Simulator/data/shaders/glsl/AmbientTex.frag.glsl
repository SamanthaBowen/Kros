#version 150

uniform sampler2D texAmbient;
uniform vec4 lightAmbient;

in vec2 texAmbientUv;

out vec4 color;

// From Clip Shader
bool GetIsClipped();

void main()
{
	if (GetIsClipped())
		discard;
	
	vec4 surfaceAmbient = texture(texAmbient, texAmbientUv).rgba;
	
	color = lightAmbient * surfaceAmbient;
}

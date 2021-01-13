#version 150

uniform sampler2D texEmissive;
uniform sampler2D texAmbient;
uniform vec4 lightAmbient;

in vec2 texEmissiveUv;
in vec2 texAmbientUv;

out vec4 color;

// From Clip Shader
bool GetIsClipped();

vec4 Add(vec4 under, vec4 over)
{
	float alpha = over.a + (1.0 - over.a) * under.a;
	vec3 rgb = ((over.a * over.rgb) + (under.a * under.rgb))/alpha;
	
	return vec4(rgb, alpha);
}

void main()
{
	if (GetIsClipped())
		discard;
	
	vec4 surfaceEmissive = texture(texEmissive, texEmissiveUv).rgba;
	vec4 surfaceAmbient = texture(texAmbient, texAmbientUv).rgba;
	
	color = Add(lightAmbient * surfaceAmbient, surfaceEmissive);
}

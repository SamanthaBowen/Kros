#version 150

uniform vec4 surfaceEmissive;
uniform vec4 surfaceAmbient;
uniform vec4 lightAmbient;

out vec4 color;

// From Clip Shader
bool GetIsClipped();

vec4 Blend(vec4 under, vec4 over)
{
	float alpha = over.a + (1.0 - over.a) * under.a;
	vec3 rgb = ((over.a * over.rgb) + ((1.0 - over.a) * under.a * under.rgb))/alpha;
	
	return vec4(rgb, alpha);
}

void main()
{
	if (GetIsClipped())
		discard;
	
	// TODO: Use blending and fix style colors to compensate.
	//color = Blend(lightAmbient * surfaceAmbient, surfaceEmissive);
	color = lightAmbient * surfaceAmbient + surfaceEmissive;
}

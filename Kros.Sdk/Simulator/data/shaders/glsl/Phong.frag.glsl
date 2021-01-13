#version 150

uniform mat4 wv;

uniform vec4 surfaceDiffuse;
uniform vec4 surfaceSpecular;
uniform float surfaceShininess;

uniform vec4 lightDiffuse;
uniform vec4 lightSpecular;
uniform vec4 lightAttenuation;
uniform vec4 lightPosition;

in vec4 fragPosition;
in vec4 fragNormal;

out vec4 color;

// From Clip Shader
bool GetIsClipped();

void main()
{
	if (GetIsClipped())
		discard;
	
	vec4 lightOffset = lightPosition - fragPosition;
	float dist = length(lightOffset);
	float attenuation = 1.0 / (lightAttenuation.y + lightAttenuation.z*dist + lightAttenuation.w*dist*dist);
	vec4 lightOffsetDir = normalize(lightOffset);
	vec4 reflection = reflect(-lightOffsetDir, fragNormal);
	vec4 viewerDir = vec4(-normalize(fragPosition.xyz), 0.0);
	
	vec4 diffuse = lightDiffuse*surfaceDiffuse * max(dot(lightOffsetDir, fragNormal), 0.0);
	vec4 specular = lightSpecular*surfaceSpecular * pow(max(dot(reflection, viewerDir), 0.0), surfaceShininess);
	
	color = attenuation * (diffuse + specular);
}

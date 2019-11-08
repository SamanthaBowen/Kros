#version 150

uniform mat4 normalMatrix;

uniform sampler2D texNormal;
uniform sampler2D texDiffuse;
uniform sampler2D texSpecularColor;
uniform float surfaceShininess;

uniform vec4 lightDiffuse;
uniform vec4 lightSpecular;
uniform vec4 lightAttenuation;
uniform vec4 lightPosition;

in vec4 fragPosition;
in vec2 texNormalUv;
in vec2 texDiffuseUv;
in vec2 texSpecularColorUv;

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
	
	vec4 normal = vec4(texture(texNormal, texNormalUv).xyz - vec3(0.5, 0.5, 0.5), 0.0);
	vec4 fragNormal = normalize(normalMatrix * normal);
	vec4 surfaceDiffuse = texture(texDiffuse, texDiffuseUv).rgba;
	vec4 surfaceSpecular = texture(texSpecularColor, texSpecularColorUv).rgba;
	
	vec4 lightOffset = lightPosition - fragPosition;
	float dist = length(lightOffset);
	float attenuation = 1.0 / (lightAttenuation.y + lightAttenuation.z*dist + lightAttenuation.w*dist*dist);
	vec4 lightOffsetDir = normalize(lightOffset);
	vec4 reflection = reflect(-lightOffsetDir, fragNormal);
	vec4 viewerDir = vec4(-normalize(fragPosition.xyz), 0.0);
	
	vec4 diffuse = lightDiffuse*surfaceDiffuse * max(dot(lightOffsetDir, fragNormal), 0.0);
	vec4 specular = lightSpecular*surfaceSpecular * pow(max(dot(reflection, viewerDir), 0.0), surfaceShininess);
	
	color = attenuation * Add(diffuse, specular);
}

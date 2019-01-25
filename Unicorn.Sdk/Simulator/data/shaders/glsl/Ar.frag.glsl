#version 150

uniform sampler2D texColor;
uniform sampler2D texDepth;

uniform mat4 proj;
uniform float farClip;

in vec2 colorUv;
in vec2 depthUv;

out vec4 color;

void main()
{
	/*
	color = texture(texColor, colorUv).rrra;
	color.b = texture(texDepth, depthUv).r/4096.0;
	
	vec4 depthPos = proj * vec4(0.0, 0.0, -farClip, 1.0);
	gl_FragDepth = depthPos.z / depthPos.w;
	*/

	color = texture(texColor, colorUv).rgba;
	
	//float z = max(-farClip, texture(texDepth, depthUv).r);
	float z = -farClip;
	vec4 depthPos = proj * vec4(0.0, 0.0, z, 1.0);
	
	gl_FragDepth = depthPos.z / depthPos.w;
}

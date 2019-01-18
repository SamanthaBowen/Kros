#version 150

uniform mat4 wv;
uniform mat4 p;

uniform vec2 tanHalfFov;

uniform mat4 texColorMat;
uniform mat4 texDepthMat;

in vec4 vertex;
in vec2 uv0;

out vec2 colorUv;
out vec2 depthUv;

void main()
{
	// Distance to optimize scaling for, in meters.
	float dist = 1.0;
	
	gl_Position =
		p * wv *
		vec4
		(
			dist * tanHalfFov.x * vertex.x,
			dist * tanHalfFov.y * vertex.y,
			vertex.z - dist,
			vertex.w
		);
	colorUv = (texColorMat * vec4(uv0, 0.0, 1.0)).xy;
	depthUv = (texDepthMat * vec4(uv0, 0.0, 1.0)).xy;
}

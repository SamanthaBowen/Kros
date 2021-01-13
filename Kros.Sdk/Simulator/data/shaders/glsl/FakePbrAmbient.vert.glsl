#version 150

uniform mat4 wvp;
uniform mat4 tex0Mat;
uniform mat4 tex1Mat;

in vec4 vertex;
in vec2 uv0;

out vec2 tex0Uv;
out vec2 tex1Uv;

void main()
{
	gl_Position = wvp * vertex;
	tex0Uv = (tex0Mat * vec4(uv0, 0.0, 1.0)).xy;
	tex1Uv = (tex1Mat * vec4(uv0, 0.0, 1.0)).xy;
}

#version 150

uniform mat4 wvp;
uniform mat4 tex0mat;

uniform vec2 imageInTextureScale;

in vec4 vertex;
in vec2 uv0;

out vec2 tex0coord;

void main()
{
	gl_Position = wvp * vertex;

	vec4 tex0coord4 = (tex0mat * vec4(uv0, 1.0, 1.0));
	tex0coord = ( (tex0coord4.xy / tex0coord4.z) + vec2(0.5, 0.5) ) * imageInTextureScale;
}

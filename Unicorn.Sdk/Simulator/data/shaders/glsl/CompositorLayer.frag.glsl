#version 150

uniform sampler2D tex0;

in vec2 tex0coord;

out vec4 color;

void main()
{
	color = texture(tex0, tex0coord).rgba;
}

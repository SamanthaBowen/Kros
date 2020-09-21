#version 150

uniform sampler2D tex0;

in vec2 tex0coord;

out vec4 color;

void main()
{
	if (0.0 <= tex0coord.x && tex0coord.x <= 1.0 && 0.0 <= tex0coord.y && tex0coord.y <= 1.0)
		color = texture(tex0, tex0coord).rgba;
	else
		color = vec4(0.0, 0.0, 0.0, 0.0);
}

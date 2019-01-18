#version 150

#ifndef UNICORN_CLIPPLANES_MAX_COUNT
#define UNICORN_CLIPPLANES_MAX_COUNT 9
#endif

uniform uint clipPlanesCount = 0u;
uniform vec4 clipPlanes[UNICORN_CLIPPLANES_MAX_COUNT];

out float clipDistances[UNICORN_CLIPPLANES_MAX_COUNT];

void SetClipDistances(vec4 outPosition)
{
	for (uint i = 0u; i < clipPlanesCount; ++i)
		clipDistances[i] = dot(outPosition, clipPlanes[i]);
}

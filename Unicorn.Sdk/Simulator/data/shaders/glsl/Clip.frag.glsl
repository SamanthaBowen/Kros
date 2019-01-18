#version 150

#ifndef UNICORN_CLIPPLANES_MAX_COUNT
#define UNICORN_CLIPPLANES_MAX_COUNT 9
#endif

uniform uint clipPlanesCount = 0u;

in float clipDistances[UNICORN_CLIPPLANES_MAX_COUNT];

bool GetIsClipped()
{
	for (uint i = 0u; i < clipPlanesCount; ++i)
	{
		// TODO: Clip behind, or clip in front of plane?
		// TODO: If Clip behind, change CPU code.
		if (clipDistances[i] > 0.0)
			return true;
	}
	
	return false;
}

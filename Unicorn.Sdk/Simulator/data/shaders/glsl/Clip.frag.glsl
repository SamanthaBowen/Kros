#version 150

#ifndef UNICORN_CLIPPLANES_MAX_COUNT
#define UNICORN_CLIPPLANES_MAX_COUNT 9
#endif

uniform uint clipPlanesCount = 0u;

#if (UNICORN_CLIPPLANES_MAX_COUNT > 0)
in float clipDistances[UNICORN_CLIPPLANES_MAX_COUNT];
#endif

bool GetIsClipped()
{
	#if (UNICORN_CLIPPLANES_MAX_COUNT > 0)
	for (uint i = 0u; i < clipPlanesCount; ++i)
	{
		// TODO: Clip behind, or clip in front of plane?
		// TODO: If Clip behind, change CPU code.
		if (clipDistances[i] > 0.0)
			return true;
	}
	#endif
	
	return false;
}

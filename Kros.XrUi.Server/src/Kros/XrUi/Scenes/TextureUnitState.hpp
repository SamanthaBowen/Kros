#ifndef Kros_XrUi_Scenes_TextureUnitState_hpp
#define Kros_XrUi_Scenes_TextureUnitState_hpp

#include "ImageHandle.hpp"
#include "SamplerHandle.hpp"

namespace Kros::XrUi::Scenes
{
	struct TextureUnitState
	{
		ImageHandle Texture;
		SamplerHandle Sampler;

		TextureUnitState();
	};
}

#endif

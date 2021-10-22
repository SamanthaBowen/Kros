#ifndef Kros_XrUi_Scenes_TextureUnitState_hpp
#define Kros_XrUi_Scenes_TextureUnitState_hpp

#include "SamplerHandle.hpp"
#include "Images/ImageHandle.hpp"

namespace Kros::XrUi::Scenes
{
	struct TextureUnitState
	{
		ImageHandle Texture;
		SamplerHandle Sampler;

		TextureUnitState();
		TextureUnitState(ImageHandle texture, SamplerHandle sampler);
	};
}

#endif

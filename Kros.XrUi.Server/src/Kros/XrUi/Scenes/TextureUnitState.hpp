#ifndef Kros_XrUi_Scenes_TextureUnitState_hpp
#define Kros_XrUi_Scenes_TextureUnitState_hpp

#include "ImageHandle.hpp"
#include "SamplerHandle.hpp"
#include "TextureTransform.hpp"

namespace Kros::XrUi::Scenes
{
	struct TextureUnitState
	{
		ImageHandle Texture;
		SamplerHandle Sampler;
		TextureTransform Transform;

		TextureUnitState();
	};
}

#endif

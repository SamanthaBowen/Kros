#ifndef Kros_XrUi_Scenes_TextureUnitViewState_hpp
#define Kros_XrUi_Scenes_TextureUnitViewState_hpp

#include "TextureUnitState.hpp"
#include "TextureTransform.hpp"

namespace Kros::XrUi::Scenes
{
	struct TextureUnitViewState
	{
		TextureUnitState TextureUnit;
		TextureTransform Transform;
	};
}

#endif

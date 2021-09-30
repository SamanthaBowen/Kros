#ifndef Kros_XrUi_Scenes_RenderTarget_hpp
#define Kros_XrUi_Scenes_RenderTarget_hpp

#include <vector>

#include "Images/ImageHandle.hpp"

namespace Kros::XrUi::Scenes
{
	struct RenderTarget
	{
		std::vector<DynamicImageHandle> Attachments;
	};
}

#endif

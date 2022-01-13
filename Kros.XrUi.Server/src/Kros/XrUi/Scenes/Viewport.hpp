#ifndef Kros_XrUi_Scenes_Viewport_hpp
#define Kros_XrUi_Scenes_Viewport_hpp

#include "RenderTargetHandle.hpp"

namespace Kros::XrUi::Scenes
{
	struct Viewport
	{
		RenderTargetHandle RenderTarget;
		Utils::BoxEdges2d<double> Rectangle;
		// TODO: Scissor

		Viewport(RenderTargetHandle renderTarget);
	};

	inline Viewport::Viewport(RenderTargetHandle renderTarget) :
		RenderTarget(move(renderTarget)),
		Rectangle(0, 1, 0, 1)
	{
	}
}

#endif

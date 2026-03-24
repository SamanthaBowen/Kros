/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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

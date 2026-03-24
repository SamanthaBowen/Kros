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

#ifndef Kros_XrUi_Compositor_hpp
#define Kros_XrUi_Compositor_hpp

#include <unordered_map>
#include <OgreRectangle2D.h>

#include "View.hpp"
#include "Scenes/RenderTargetHandle.hpp"

namespace Kros::XrUi
{
	//! \brief Composites renderered LayerFrames onto OGRE Render Targets.
	class Compositor
	{
		public:
			Compositor();
			~Compositor();

			//! \brief Remove all view render targets.
			void ClearViews();

			/*!
				\brief Set the render target for the given View.
				\param mirrorsY Whether the Y coordinate should be the opposite of what is conventional for OGRE.
			*/
			void SetViewRenderTarget(const View *view, Scenes::RenderTargetHandle renderTarget, bool mirrorsY = false);

			//! \brief Render composite of the given LayerFrames.
			void Render(const std::vector<LayerFrame> &layerFrames);

			//! \brief Render composite of the given LayerFrames.
			void Render(std::vector<LayerFrame> &&layerFrames);
		private:
			struct ViewCompositor;

			Ogre::SceneManager *mScene;
			Ogre::Camera *mCamera;
			std::unordered_map<const View *, std::unique_ptr<ViewCompositor>> mViewCompositors;
			std::unique_ptr<Ogre::Rectangle2D> mRectangle;
	};
}

#endif

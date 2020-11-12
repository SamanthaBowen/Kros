#ifndef Unicorn_Xr_Compositor_hpp
#define Unicorn_Xr_Compositor_hpp

#include <unordered_map>
#include <OgreRectangle2D.h>

#include "View.hpp"

namespace Unicorn::Xr
{
	/*!
		\brief Composites renderered LayerFrames onto OGRE Render Targets.
	*/
	class Compositor
	{
		public:
			/*!
				\param mirrorsY Whether the Y coordinate should be the opposite of what is conventional for OGRE.
			*/
			Compositor(bool mirrorsY = false);

			~Compositor();

			/*!
				\brief Remove all view render targets.
			*/
			void ClearViews();

			/*!
				\brief Set the render target for the given View.
			*/
			void SetViewRenderTarget(const View *view, Ogre::RenderTarget *renderTarget);

			/*!
				\brief Render composite of the given LayerFrames.
			*/
			void Render(const std::vector<LayerFrame> &layerFrames);

			/*!
				\brief Render composite of the given LayerFrames.
			*/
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

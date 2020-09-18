#ifndef Unicorn_Xr_Compositor_hpp
#define Unicorn_Xr_Compositor_hpp

#include <unordered_map>
#include <OgreRectangle2D.h>

#include "View.hpp"

namespace Unicorn::Xr
{
	class Compositor
	{
		public:
			Compositor(bool mirrorsY = false);
			~Compositor();

			void ClearViews();
			void SetViewRenderTarget(const View *view, Ogre::RenderTarget *renderTarget);

			void Render(const std::vector<LayerFrame> &layerFrames);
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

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
			Compositor();
			~Compositor();

			void AddView(const View *view, Ogre::RenderTarget *renderTarget);

			void Render(const std::vector<LayerFrame> &layerFrames);
			void Render(std::vector<LayerFrame> &&layerFrames);
		private:
			struct ViewCompositor;

			std::unordered_map<const View *, std::unique_ptr<ViewCompositor>> mViewCompositors;
			std::unique_ptr<Ogre::SceneManager> mScene;
			std::unique_ptr<Ogre::Rectangle2D> mRectangle;
			Ogre::Camera *mCamera;
	};
}

#endif

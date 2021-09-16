#ifndef Kros_XrUi_Scenes_RenderTargetHandle_hpp
#define Kros_XrUi_Scenes_RenderTargetHandle_hpp

#include <memory>

namespace Ogre
{
	class RenderTarget;
}

namespace Kros::XrUi::Scenes
{
	class RenderTargetHandle
	{
		public:
			RenderTargetHandle(std::shared_ptr<Ogre::RenderTarget> ogre);

			std::shared_ptr<Ogre::RenderTarget> GetOgre() const;
		private:
			std::shared_ptr<Ogre::RenderTarget> mOgre;
	};
}

#endif

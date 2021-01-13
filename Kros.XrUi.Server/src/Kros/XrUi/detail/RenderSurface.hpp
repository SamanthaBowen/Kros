#ifndef Kros_XrUi_detail_RenderSurface_hpp
#define Kros_XrUi_detail_RenderSurface_hpp

#include <OgreRenderTarget.h>

namespace Kros::XrUi::detail
{
	class RenderSurface
	{
		public:
			RenderSurface(Ogre::RenderTarget *ogre);

			Ogre::RenderTarget *GetOgre() const;
		private:
			Ogre::RenderTarget *mOgre;
	};

	inline RenderSurface::RenderSurface(Ogre::RenderTarget *ogre) :
		mOgre(ogre)
	{
	}

	inline Ogre::RenderTarget *RenderSurface::GetOgre() const
	{
		return mOgre;
	}
}

#endif

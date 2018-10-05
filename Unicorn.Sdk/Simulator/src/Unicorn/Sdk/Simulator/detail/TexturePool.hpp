#ifndef Unicorn_Sdk_Simulator_detail_TexturePool_hpp
#define Unicorn_Sdk_Simulator_detail_TexturePool_hpp

#include <atomic>
#include <boost/lockfree/stack.hpp>
#include <OgreTexture.h>

namespace Unicorn::Sdk::Simulator::detail
{
	class TexturePool
	{
		public:
			TexturePool(Ogre::TextureType textureType, Ogre::uint width, Ogre::uint height, int mipmapsCount, Ogre::PixelFormat pixelFormat);

			std::shared_ptr<Ogre::Texture> Allocate();
			void Free(std::shared_ptr<Ogre::Texture> &&obj);
		private:
			std::atomic<size_t> mNextId;
			Ogre::TextureType mTextureType;
			Ogre::uint mWidth;
			Ogre::uint mHeight;
			int mMipmapsCount;
			Ogre::PixelFormat mPixelFormat;

			boost::lockfree::stack
			<
				std::shared_ptr<Ogre::Texture>,
				boost::lockfree::fixed_sized<false>
			>
			mStack;
	};
}

#endif

#include "TexturePool.hpp"

#include <OgreResourceManager.h>
#include <OgreTextureManager.h>

using namespace std;
using namespace Ogre;
using namespace Unicorn::Sdk::Simulator::detail;

TexturePool::TexturePool(TextureType textureType, uint width, uint height, int mipmapsCount, PixelFormat pixelFormat) :
	mNextId(0),
	mTextureType(textureType),
	mWidth(width),
	mHeight(height),
	mMipmapsCount(mipmapsCount),
	mPixelFormat(pixelFormat),
	mStack(0)
{
}

shared_ptr<Texture> TexturePool::Allocate()
{
	shared_ptr<Texture> obj;

	if (!mStack.pop(obj))
	{
		size_t id = mNextId++;

		obj =
			TextureManager::getSingleton().createManual
			(
				"Unicorn_Sdk_Simulator_" + to_string(uint64_t(this)) + "_" + to_string(id),
				ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
				mTextureType,
				mWidth, mHeight,
				mMipmapsCount,
				mPixelFormat,
				TU_DYNAMIC_WRITE_ONLY_DISCARDABLE
			);
	}

	return obj;
}

void TexturePool::Free(shared_ptr<Texture> &&obj)
{
	mStack.push(move(obj));
}

#include "ImageHandle.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;

ImageHandle::ImageHandle(shared_ptr<Ogre::Texture> ogre) :
	mOgre(move(ogre))
{
}

size_t ImageHandle::hash_code() const
{
	return std::hash<const Ogre::Texture *>()(mOgre.get());
}

shared_ptr<Ogre::Texture> ImageHandle::GetOgreTexture() const &
{
	return mOgre;
}

shared_ptr<Ogre::Texture> ImageHandle::GetOgreTexture() &&
{
	return std::move(mOgre);
}

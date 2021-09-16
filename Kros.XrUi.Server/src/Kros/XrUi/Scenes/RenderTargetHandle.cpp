#include "RenderTargetHandle.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;

RenderTargetHandle::RenderTargetHandle(shared_ptr<Ogre::RenderTarget> ogre) :
	mOgre(move(ogre))
{
}

shared_ptr<Ogre::RenderTarget> RenderTargetHandle::GetOgre() const
{
	return mOgre;
}

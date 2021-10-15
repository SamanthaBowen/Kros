#include "MeshHandle.hpp"

#include <OgreMesh.h>

using namespace std;
using namespace Kros::XrUi::Scenes;

MeshHandle::MeshHandle(shared_ptr<Ogre::Mesh> ogre) :
	mOgre(move(ogre))
{
}

MeshHandle::operator bool() const
{
	return bool(mOgre);
}

void MeshHandle::assign(std::nullptr_t rhs)
{
	mOgre = rhs;
}

size_t MeshHandle::hash_code() const
{
	return std::hash<const Ogre::Mesh *>()(mOgre.get());
}

shared_ptr<Ogre::Mesh> MeshHandle::GetOgre() const &
{
	return mOgre;
}

shared_ptr<Ogre::Mesh> MeshHandle::GetOgre() &&
{
	return std::move(mOgre);
}

#include "WireCube.hpp"

#include <OgreEntity.h>
#include <OgreMesh.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;

WireCube::WireCube(Material material) :
	WireCube(material, { 1.0, 1.0, 1.0 })
{
}

WireCube::WireCube(Material material, const Size &size) :
	MovableEntity("Wire Cube"),
	mSize(size),
	mMaterial(material),
	mOgreInner(nullptr),
	mOgreEntity(nullptr)
{
}

void WireCube::SetSize(const Size &size)
{
	mSize = size;

	if (mOgreInner)
		mOgreInner->setScale(X(mSize), Y(mSize), Z(mSize));
}

void WireCube::SetMaterial(Material material)
{
	mMaterial = material;

	if (mOgreEntity)
		mOgreEntity->setMaterial(GetTheme()->GetMaterial(mMaterial));
}

void WireCube::HandleSceneChanged()
{
	auto sceneNode = GetSceneNode();

	if (sceneNode)
	{
		auto theme = GetTheme();

		mOgreInner = sceneNode->createChildSceneNode();
		mOgreInner->setScale(X(mSize), Y(mSize), Z(mSize));

		mOgreEntity = sceneNode->getCreator()->createEntity(theme->GetWireCubeMesh());
		mOgreEntity->setMaterial(GetTheme()->GetMaterial(mMaterial));

		mOgreInner->attachObject(mOgreEntity);
	}
	else
		mOgreInner = nullptr;
}

#include "WireCube.hpp"

#include <OgreEntity.h>
#include <OgreMesh.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Unicorn/Xr/detail/Theme.hpp"
#include "Unicorn/Xr/Reference/Metric.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;

WireCube::WireCube(Material material) :
	WireCube(material, { 1.0*m, 1.0*m, 1.0*m })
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

	const auto sizeInMeters = mSize / si::meters;

	if (mOgreInner)
		mOgreInner->setScale(X(sizeInMeters), Y(sizeInMeters), Z(sizeInMeters));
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
		mOgreInner->setScale(X(mSize) / si::meters, Y(mSize) / si::meters, Z(mSize) / si::meters);

		mOgreEntity = sceneNode->getCreator()->createEntity(theme->GetWireCubeMesh());
		mOgreEntity->setMaterial(GetTheme()->GetMaterial(mMaterial));

		mOgreInner->attachObject(mOgreEntity);
	}
	else
		mOgreInner = nullptr;
}

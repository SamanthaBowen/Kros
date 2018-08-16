#include "InsideOutCube.hpp"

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

InsideOutCube::InsideOutCube() :
	InsideOutCube(Material::Test, { 1.0*m, 1.0*m, 1.0*m })
{
}

InsideOutCube::InsideOutCube(Material material) :
	InsideOutCube(material, { 1.0*m, 1.0*m, 1.0*m })
{
}

InsideOutCube::InsideOutCube(Material material, const vec<Length, 3> &size) :
	MovableEntity("Inside Out Cube"),
	mSize(size),
	mMaterial(material),
	mOgreInner(nullptr),
	mOgreEntity(nullptr)
{
}

void InsideOutCube::SetSize(const vec<Length, 3> &size)
{
	mSize = size;

	const auto sizeInMeters = mSize / si::meters;

	if (mOgreInner)
		mOgreInner->setScale(X(sizeInMeters), Y(sizeInMeters), Z(sizeInMeters));
}

void InsideOutCube::SetMaterial(Material material)
{
	mMaterial = material;

	if (mOgreEntity)
		mOgreEntity->setMaterial(GetTheme()->GetMaterial(mMaterial));
}

void InsideOutCube::HandleSceneChanged()
{
	auto sceneNode = GetSceneNode();

	if (sceneNode)
	{
		auto theme = GetTheme();

		const auto sizeInMeters = mSize / si::meters;

		mOgreInner = sceneNode->createChildSceneNode();
		mOgreInner->setScale(X(sizeInMeters), Y(sizeInMeters), Z(sizeInMeters));

		mOgreEntity = sceneNode->getCreator()->createEntity(theme->GetInsideOutCubeMesh());
		mOgreEntity->setMaterial(GetTheme()->GetMaterial(mMaterial));

		mOgreInner->attachObject(mOgreEntity);
	}
	else
		mOgreInner = nullptr;
}

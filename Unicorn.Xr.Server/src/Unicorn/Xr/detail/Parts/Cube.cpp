#include "Cube.hpp"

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
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;

Cube::Cube() :
	Cube(Material::Test, { 1.0*m, 1.0*m, 1.0*m })
{
}

Cube::Cube(Material material) :
	Cube(material, { 1.0*m, 1.0*m, 1.0*m })
{
}

Cube::Cube(Material material, const vec<Length, 3> &size) :
	MovableEntity("Cube"),
	mSize(size),
	mMaterial(material),
	mOgreInner(nullptr),
	mOgreEntity(nullptr)
{
}

void Cube::SetSize(const vec<Length, 3> &size)
{
	mSize = size;

	if (mOgreInner)
	{
		const auto sizeInMeters = mSize / si::meters;

		mOgreInner->setScale(X(sizeInMeters), Y(sizeInMeters), Z(sizeInMeters));
	}
}

void Cube::SetMaterial(Material material)
{
	mMaterial = material;

	if (mOgreEntity)
		mOgreEntity->setMaterial(GetTheme()->GetMaterial(mMaterial));
}

void Cube::HandleSceneChanged()
{
	auto sceneNode = GetSceneNode();

	if (sceneNode)
	{
		auto theme = GetTheme();

		mOgreInner = sceneNode->createChildSceneNode();
		mOgreInner->setScale(X(mSize) / si::meters, Y(mSize) / si::meters, Z(mSize) / si::meters);

		mOgreEntity = sceneNode->getCreator()->createEntity(theme->GetCubeMesh());
		mOgreEntity->setMaterial(GetTheme()->GetMaterial(mMaterial));

		mOgreInner->attachObject(mOgreEntity);
	}
	else
		mOgreInner = nullptr;
}

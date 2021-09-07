#include "Plane.hpp"

#include <boost/qvm/swizzle.hpp>

#include <OgreEntity.h>
#include <OgreMesh.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Kros/XrUi/detail/Theme.hpp"
#include "Kros/XrUi/Reference/Metric.hpp"
#include "Kros/XrUi/Scenes/Materials/FallbackMaterial.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;

Plane::Plane(bool isDoubleSided) :
	Plane({ 1*m, 1*m }, isDoubleSided)
{
}

Plane::Plane(boost::qvm::vec<Length, 2> size, bool isDoubleSided) :
	MovableEntity("Plane"),
	mIsDoubleSided(isDoubleSided),
	mSize(size),
	mMaterial(FallbackMaterial())
{
}

void Plane::SetSize(const vec<Length, 2> &size)
{
	mSize = size;
	
	if (mMeshInstance)
		mMeshInstance->SetScale(XY0(mSize));
}

void Plane::SetIsDoubleSided(bool isDoubleSided)
{
	mIsDoubleSided = isDoubleSided;

	auto theme = GetTheme();
	auto mesh = mIsDoubleSided ? theme->GetPlaneMesh() : theme->GetOneSidedPlaneMesh();

	if (mesh)
	{
		mMeshInstance = AddChildUnowned(make_unique<MeshInstance>(move(mesh)));
		mMeshInstance->SetScale(XY0(mSize));
		mMeshInstance->SetMaterial(mMaterial);
	}
}

void Plane::SetMaterial(const Scenes::Material &material)
{
	mMaterial = material;

	if (mMeshInstance)
		mMeshInstance->SetMaterial(mMaterial);
}

void Plane::HandleThemeChanged()
{
	auto theme = GetTheme();
	auto mesh = mIsDoubleSided ? theme->GetPlaneMesh() : theme->GetOneSidedPlaneMesh();

	if (mesh)
	{
		mMeshInstance = AddChildUnowned(make_unique<MeshInstance>(move(mesh)));
		mMeshInstance->SetScale(XY0(mSize));
		mMeshInstance->SetMaterial(mMaterial);
	}
}

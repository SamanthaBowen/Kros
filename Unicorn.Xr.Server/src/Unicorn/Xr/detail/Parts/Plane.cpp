#include "Plane.hpp"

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
using namespace Unicorn::Xr::Styling;

Plane::Plane(bool isDoubleSided) :
	Plane({ 1*m, 1*m }, isDoubleSided)
{
}

Plane::Plane(boost::qvm::vec<Length, 2> size, bool isDoubleSided) :
	MovableEntity("Plane"),
	mSize(size),
	mIsDoubleSided(isDoubleSided),
	mProxy(AddChildUnowned(make_unique<Proxy>()))
{
	mProxy->SetScale(X(mSize) / si::meters, Y(mSize) / si::meters, 1.0);
}

void Plane::SetSize(const vec<Length, 2> &size)
{
	mSize = size;
	mProxy->SetScale(X(mSize) / si::meters, Y(mSize) / si::meters, 1.0);
}

void Plane::SetIsDoubleSided(bool isDoubleSided)
{
	mIsDoubleSided = isDoubleSided;

	auto theme = GetTheme();

	if (mIsDoubleSided)
		mProxy->SetMesh(theme->GetPlaneMesh());
	else
		mProxy->SetMesh(theme->GetOneSidedPlaneMesh());
}

void Plane::SetMaterial(const Styling::Material &material)
{
	mProxy->SetMaterial(material.GetOgreMaterial());
}

void Plane::HandleThemeChanged()
{
	auto theme = GetTheme();

	if (mIsDoubleSided)
		mProxy->SetMesh(theme->GetPlaneMesh());
	else
		mProxy->SetMesh(theme->GetOneSidedPlaneMesh());
}

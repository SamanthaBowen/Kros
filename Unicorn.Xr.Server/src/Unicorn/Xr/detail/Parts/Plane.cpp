#include "Plane.hpp"

#include <OgreEntity.h>
#include <OgreMesh.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Unicorn/Xr/detail/Theme.hpp"
#include "Unicorn/Xr/Reference/Metric.hpp"

#include "Proxy.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;

Plane::Plane(Material material, bool isDoubleSided) :
	Plane(material, { 1*m, 1*m }, isDoubleSided)
{
}

Plane::Plane(Material material, boost::qvm::vec<Length, 2> size, bool isDoubleSided) :
	MovableEntity("Plane"),
	mSize(size),
	mIsDoubleSided(isDoubleSided),
	mMaterial(material),
	mProxy(AddChild(yield_shared(new Proxy())))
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

void Plane::SetMaterial(Material material)
{
	mMaterial = material;
	mProxy->SetMaterial(GetTheme()->GetMaterial(mMaterial));
}

void Plane::HandleThemeChanged()
{
	auto theme = GetTheme();

	if (mIsDoubleSided)
		mProxy->SetMesh(theme->GetPlaneMesh());
	else
		mProxy->SetMesh(theme->GetOneSidedPlaneMesh());

	mProxy->SetMaterial(theme->GetMaterial(mMaterial));
}

#include "Plane.hpp"

#include <OgreEntity.h>
#include <OgreMesh.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include "Kros/XrUi/detail/Theme.hpp"
#include "Kros/XrUi/Reference/Metric.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Styling;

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

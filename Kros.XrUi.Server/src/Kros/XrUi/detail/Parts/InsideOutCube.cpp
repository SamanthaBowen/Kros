#include "InsideOutCube.hpp"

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

InsideOutCube::InsideOutCube(bool hasFront) :
	InsideOutCube({ 1.0*m, 1.0*m, 1.0*m }, hasFront)
{
}

InsideOutCube::InsideOutCube(const vec<Length, 3> &size, bool hasFront) :
	MovableEntity("Inside Out Cube"),
	mSize(size),
	mHasFront(hasFront),
	mProxy(AddChildUnowned(make_unique<Proxy>()))
{
	mProxy->SetScale(mSize / si::meters);
}

void InsideOutCube::SetSize(const vec<Length, 3> &size)
{
	mSize = size;
	mProxy->SetScale(mSize / si::meters);
}

bool InsideOutCube::GetHasFront() const
{
	return mHasFront;
}

void InsideOutCube::SetHasFront(bool hasFront)
{
	mHasFront = hasFront;
	
	if (mHasFront)
		mProxy->SetMesh(GetTheme()->GetInsideOutCubeMesh());
	else
		mProxy->SetMesh(GetTheme()->GetFrontlessInsideOutCubeMesh());
}

void InsideOutCube::SetMaterial(const Styling::Material &material)
{
	mProxy->SetMaterial(material.GetOgreMaterial());
}

void InsideOutCube::HandleThemeChanged()
{
	auto theme = GetTheme();

	if (mHasFront)
		mProxy->SetMesh(theme->GetInsideOutCubeMesh());
	else
		mProxy->SetMesh(theme->GetFrontlessInsideOutCubeMesh());
}

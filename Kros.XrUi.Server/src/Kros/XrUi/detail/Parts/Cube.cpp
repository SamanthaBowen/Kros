#include "Cube.hpp"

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

Cube::Cube(bool hasFront) :
	Cube({ 1.0*m, 1.0*m, 1.0*m }, hasFront)
{
}

Cube::Cube(const vec<Length, 3> &size, bool hasFront) :
	MovableEntity("Cube"),
	mSize(size),
	mHasFront(hasFront),
	mProxy(AddChildUnowned(make_unique<Proxy>()))
{
	mProxy->SetScale(mSize / si::meters);
}

Cube::Cube(const Size &size, const Styling::Material &material) :
	Cube(size)
{
	SetMaterial(material);
}

void Cube::SetSize(const vec<Length, 3> &size)
{
	mSize = size;
	mProxy->SetScale(mSize / si::meters);
}

bool Cube::GetHasFront() const
{
	return mHasFront;
}

void Cube::SetHasFront(bool hasFront)
{
	mHasFront = hasFront;
	
	if (mHasFront)
		mProxy->SetMesh(GetTheme()->GetCubeMesh());
	else
		mProxy->SetMesh(GetTheme()->GetFrontlessCubeMesh());
}

void Cube::SetMaterial(const Styling::Material &material)
{
	mProxy->SetMaterial(material.GetOgreMaterial());
}

void Cube::HandleThemeChanged()
{
	auto theme = GetTheme();

	if (mHasFront)
		mProxy->SetMesh(theme->GetCubeMesh());
	else
		mProxy->SetMesh(theme->GetFrontlessCubeMesh());
}

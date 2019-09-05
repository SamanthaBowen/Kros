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

Cube::Cube(Material material, bool hasFront) :
	Cube(material, { 1.0*m, 1.0*m, 1.0*m }, hasFront)
{
}

Cube::Cube(Material material, const vec<Length, 3> &size, bool hasFront) :
	MovableEntity("Cube"),
	mSize(size),
	mHasFront(hasFront),
	mMaterial(material),
	mProxy(AddChildUnowned(make_unique<Proxy>()))
{
	mProxy->SetScale(mSize / si::meters);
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

void Cube::SetMaterial(Material material)
{
	mMaterial = material;
	mProxy->SetMaterial(GetTheme()->GetMaterial(mMaterial));
}

void Cube::HandleThemeChanged()
{
	auto theme = GetTheme();

	if (mHasFront)
		mProxy->SetMesh(theme->GetCubeMesh());
	else
		mProxy->SetMesh(theme->GetFrontlessCubeMesh());
	
	mProxy->SetMaterial(theme->GetMaterial(mMaterial));
}

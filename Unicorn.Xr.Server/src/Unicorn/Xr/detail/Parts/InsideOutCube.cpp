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

InsideOutCube::InsideOutCube(Material material, bool hasFront) :
	InsideOutCube(material, { 1.0*m, 1.0*m, 1.0*m }, hasFront)
{
}

InsideOutCube::InsideOutCube(Material material, const vec<Length, 3> &size, bool hasFront) :
	MovableEntity("Inside Out Cube"),
	mSize(size),
	mHasFront(hasFront),
	mMaterial(material),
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

void InsideOutCube::SetMaterial(Material material)
{
	mMaterial = material;
	mProxy->SetMaterial(GetTheme()->GetMaterial(mMaterial));
}

void InsideOutCube::HandleThemeChanged()
{
	auto theme = GetTheme();

	if (mHasFront)
		mProxy->SetMesh(theme->GetInsideOutCubeMesh());
	else
		mProxy->SetMesh(theme->GetFrontlessInsideOutCubeMesh());
	
	mProxy->SetMaterial(theme->GetMaterial(mMaterial));
}

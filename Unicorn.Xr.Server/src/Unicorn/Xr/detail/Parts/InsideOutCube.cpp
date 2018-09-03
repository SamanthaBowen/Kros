#include "InsideOutCube.hpp"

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
	mProxy(AddChild(yield_shared(new Proxy())))
{
	mProxy->SetScale(mSize / si::meters);
}

void InsideOutCube::SetSize(const vec<Length, 3> &size)
{
	mSize = size;
	mProxy->SetScale(mSize / si::meters);
}

void InsideOutCube::SetMaterial(Material material)
{
	mMaterial = material;
	mProxy->SetMaterial(GetTheme()->GetMaterial(mMaterial));
}

void InsideOutCube::HandleThemeChanged()
{
	auto theme = GetTheme();

	mProxy->SetMesh(theme->GetInsideOutCubeMesh());
	mProxy->SetMaterial(theme->GetMaterial(mMaterial));
}

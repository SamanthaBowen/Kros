#include "Cube.hpp"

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
	mProxy(AddChild(yield_shared(new Proxy())))
{
	mProxy->SetScale(mSize / si::meters);
}

void Cube::SetSize(const vec<Length, 3> &size)
{
	mSize = size;
	mProxy->SetScale(mSize / si::meters);
}

void Cube::SetMaterial(Material material)
{
	mMaterial = material;
	mProxy->SetMaterial(GetTheme()->GetMaterial(mMaterial));
}

void Cube::HandleThemeChanged()
{
	auto theme = GetTheme();

	mProxy->SetMesh(theme->GetCubeMesh());
	mProxy->SetMaterial(theme->GetMaterial(mMaterial));
}

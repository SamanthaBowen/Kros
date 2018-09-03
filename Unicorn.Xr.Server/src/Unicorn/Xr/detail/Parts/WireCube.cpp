#include "WireCube.hpp"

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

WireCube::WireCube(Material material) :
	WireCube(material, { 1.0*m, 1.0*m, 1.0*m })
{
}

WireCube::WireCube(Material material, const Size &size) :
	MovableEntity("Wire Cube"),
	mSize(size),
	mMaterial(material),
	mProxy(AddChild(yield_shared(new Proxy())))
{
	mProxy->SetScale(mSize / si::meters);
}

void WireCube::SetSize(const Size &size)
{
	mSize = size;
	mProxy->SetScale(mSize / si::meters);
}

void WireCube::SetMaterial(Material material)
{
	mMaterial = material;
	mProxy->SetMaterial(GetTheme()->GetMaterial(mMaterial));
}

void WireCube::HandleThemeChanged()
{
	auto theme = GetTheme();

	mProxy->SetMesh(theme->GetWireCubeMesh());
	mProxy->SetMaterial(theme->GetMaterial(mMaterial));
}

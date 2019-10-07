#include "WireCube.hpp"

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

WireCube::WireCube() :
	WireCube({ 1.0*m, 1.0*m, 1.0*m })
{
}

WireCube::WireCube(const Size &size) :
	MovableEntity("Wire Cube"),
	mSize(size),
	mProxy(AddChildUnowned(make_unique<Proxy>()))
{
	mProxy->SetScale(mSize / si::meters);
}

void WireCube::SetSize(const Size &size)
{
	mSize = size;
	mProxy->SetScale(mSize / si::meters);
}

void WireCube::SetMaterial(const Styling::Material &material)
{
	mProxy->SetMaterial(material.GetOgreMaterial());
}

void WireCube::HandleThemeChanged()
{
	mProxy->SetMesh(GetTheme()->GetWireCubeMesh());
}

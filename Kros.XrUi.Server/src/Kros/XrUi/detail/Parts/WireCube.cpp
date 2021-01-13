#include "WireCube.hpp"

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

#include "IsoscelesTriangularPrism.hpp"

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

IsoscelesTriangularPrism::IsoscelesTriangularPrism() :
	IsoscelesTriangularPrism({ 1.0*m, 1.0*m, 1.0*m })
{
}

IsoscelesTriangularPrism::IsoscelesTriangularPrism(const vec<Length, 3> &size) :
	MovableEntity("Isosceles Triangular Prism"),
	mSize(size),
	mProxy(AddChildUnowned(make_unique<Proxy>()))
{
	mProxy->SetScale(mSize / si::meters);
}

void IsoscelesTriangularPrism::SetSize(const vec<Length, 3> &size)
{
	mSize = size;
	mProxy->SetScale(mSize / si::meters);
}

void IsoscelesTriangularPrism::SetWidth(Length width)
{
	SetSize({ width, Y(mSize), Z(mSize) });
}

void IsoscelesTriangularPrism::SetHeight(Length height)
{
	SetSize({ X(mSize), height, Z(mSize) });
}

void IsoscelesTriangularPrism::SetThickness(Length thickness)
{
	SetSize({ X(mSize), Y(mSize), thickness });
}

void IsoscelesTriangularPrism::SetMaterial(const Styling::Material &material)
{
	mProxy->SetMaterial(material.GetOgreMaterial());
}

void IsoscelesTriangularPrism::HandleThemeChanged()
{
	mProxy->SetMesh(GetTheme()->GetIsoscelesTriangularPrismMesh());
}

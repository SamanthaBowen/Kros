#include "IsoscelesTriangularPrism.hpp"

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

IsoscelesTriangularPrism::IsoscelesTriangularPrism() :
	IsoscelesTriangularPrism(Material::Test, { 1.0*m, 1.0*m, 1.0*m })
{
}

IsoscelesTriangularPrism::IsoscelesTriangularPrism(Material material) :
	IsoscelesTriangularPrism(material, { 1.0*m, 1.0*m, 1.0*m })
{
}

IsoscelesTriangularPrism::IsoscelesTriangularPrism(Material material, const vec<Length, 3> &size) :
	MovableEntity("Isosceles Triangular Prism"),
	mSize(size),
	mMaterial(material),
	mProxy(AddChild(yield_shared(new Proxy())))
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

void IsoscelesTriangularPrism::SetMaterial(Material material)
{
	mMaterial = material;
	mProxy->SetMaterial(GetTheme()->GetMaterial(mMaterial));
}

void IsoscelesTriangularPrism::HandleThemeChanged()
{
	auto theme = GetTheme();

	mProxy->SetMesh(theme->GetIsoscelesTriangularPrismMesh());
	mProxy->SetMaterial(theme->GetMaterial(mMaterial));
}

#include "IsoscelesTriangularPrism.hpp"

#include "Kros/XrUi/detail/Theme.hpp"
#include "Kros/XrUi/Reference/MeasurementUnits.hpp"
#include "Kros/XrUi/Scenes/Materials/FallbackMaterial.hpp"
#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;

IsoscelesTriangularPrism::IsoscelesTriangularPrism() :
	IsoscelesTriangularPrism({ 1.0*m, 1.0*m, 1.0*m })
{
}

IsoscelesTriangularPrism::IsoscelesTriangularPrism(vec<Length, 3> size) :
	MovableEntity("Isosceles Triangular Prism"),
	mSize(size)
{
	SetMaterial(FallbackMaterial());
}

void IsoscelesTriangularPrism::SetSize(vec<Length, 3> size)
{
	mSize = size;

	if (mMeshInstance)
		mMeshInstance->SetScale(mSize);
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

void IsoscelesTriangularPrism::SetMaterial(const Scenes::Material& material)
{
	mMaterial = Renderer::GetInstance()->MakeMaterial(material);

	if (mMeshInstance)
		mMeshInstance->SetMaterial(mMaterial);
}

void IsoscelesTriangularPrism::HandleThemeChanged()
{
	auto mesh = GetTheme()->GetIsoscelesTriangularPrismMesh();

	if (mesh)
	{
		mMeshInstance = AddChildUnowned(make_unique<MeshInstance>(move(mesh)));
		mMeshInstance->SetScale(mSize);
		mMeshInstance->SetMaterial(mMaterial);
	}
}

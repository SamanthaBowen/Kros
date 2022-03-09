#include "Cube.hpp"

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

Cube::Cube() :
	Cube({ 1.0*m, 1.0*m, 1.0*m })
{
}

Cube::Cube(vec<Length, 3> size) :
	Cube(size, FallbackMaterial())
{
}

Cube::Cube(Size size, const Scenes::Material& material) :
	MovableEntity("Cube"),
	mSize(size)
{
	SetMaterial(material);
}

Cube::Cube(const Scenes::Material& material) :
	Cube({ 1.0*m, 1.0*m, 1.0*m }, material)
{
}


void Cube::SetSize(const vec<Length, 3> &size)
{
	mSize = size;

	if (mMeshInstance)
		mMeshInstance->SetScale(mSize);
}

void Cube::SetMaterial(const Scenes::Material& material)
{
	mMaterial = Renderer::GetInstance()->MakeMaterial(material);

	if (mMeshInstance)
		mMeshInstance->SetMaterial(mMaterial);
}

void Cube::HandleThemeChanged()
{
	auto mesh = GetTheme()->GetCubeMesh();

	if (mesh)
	{
		mMeshInstance = AddChildUnowned(make_unique<MeshInstance>(move(mesh)));
		mMeshInstance->SetScale(mSize);
		mMeshInstance->SetMaterial(mMaterial);
	}
}

#include "Cursor.hpp"

#include <Kros/XrUi/detail/Theme.hpp>
#include <Kros/XrUi/detail/Parts/Cube.hpp>
#include <Kros/XrUi/Reference/Metric.hpp>

using namespace std;
using namespace boost::qvm;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;

using namespace Kros::Sdk::Simulator;

Cursor::Cursor() :
	MovableEntity("Cursor"),
	mMode(Mode::Normal),
	mCube(AddChildUnowned(make_unique<Cube>(vec<Length, 3>{ 0.01*m, 0.01*m, 0.01*m }))),
	mLight(AddChildUnowned(make_unique<PointLight>()))
{
	// TODO: Configure Light
}

Cursor::~Cursor()
{
}

Cursor::Mode Cursor::GetMode() const
{
	return mMode;
}

void Cursor::SetMode(Cursor::Mode mode)
{
	mMode = mode;

	UpdateMaterial();
}

void Cursor::HandleThemeChanged()
{
	UpdateMaterial();
}

void Cursor::UpdateMaterial()
{
	switch (mMode)
	{
		case Mode::Normal:
		default:
			mCube->SetMaterial(GetTheme()->GetTestMaterial());
			break;
		case Mode::Push:
			mCube->SetMaterial(GetTheme()->GetMaterial(XrUi::detail::Material::Danger));
			break;
	}
}

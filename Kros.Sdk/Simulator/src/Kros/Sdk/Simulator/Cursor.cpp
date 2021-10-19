#include "Cursor.hpp"

#include <Kros/XrUi/detail/Theme.hpp>
#include <Kros/XrUi/detail/Parts/Cube.hpp>
#include <Kros/XrUi/Reference/Metric.hpp>

#include "Kros/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Styling;

using namespace Kros::Sdk::Simulator;
using namespace Kros::Sdk::Simulator::Reference;

Cursor::Cursor() :
	StylableEntity("Cursor"),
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

	switch (mMode)
	{
		case Mode::Normal:
		default:
			SetSpecifiedStyle
			(
				StyleBlock
				{
					ColorStyleSpec
					{
						ColoraSpec::Unspecified,
						ColoraSpec::Unspecified,
						DodgerBlue
					}
				}
			);
			break;
		case Mode::Push:
			SetSpecifiedStyle
			(
				StyleBlock
				{
					ColorStyleSpec
					{
						ColoraSpec::Unspecified,
						ColoraSpec::Unspecified,
						Tomato
					}
				}
			);
			break;
	}
}

void Cursor::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	// TODO: Use Style Material instead and use Type Selector with PseudoTag.
	mCube->SetMaterial(GetEffectiveStyle().Model.AccentMaterial);
}

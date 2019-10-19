#define BOOST_BIND_NO_PLACEHOLDERS

#include "SliderEndHandle.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::detail;

SliderEndHandle::SliderEndHandle
(
	shared_ptr<Source<double>> valueSource,
	shared_ptr<Sources::Source<pair<double, double>>> boundsSource
) :
	SliderHandle(move(boundsSource)),
	mWrapperSource(move(valueSource))
{
}

double SliderEndHandle::GetValue()
{
	return mWrapperSource.GetValue();
}

double SliderEndHandle::GetValueNocrash()
{
	if (auto value = mWrapperSource.TryGetValue())
		return *value;
	else
		return 0;
}

void SliderEndHandle::SetValue(double value)
{
	mWrapperSource.SetValue(value);
}

void SliderEndHandle::HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle)
{
	// Z-Axis Handles Depend on Flow
	UpdateParts();
}

void SliderEndHandle::HandleThemeChanged()
{
	UpdateParts();
	
	SetMaterials
	(
		GetTheme()->GetMaterial(Xr::detail::Material::Regular),
		GetTheme()->GetMaterial(Xr::detail::Material::Highlighted)
	);
}

void SliderEndHandle::UpdateParts()
{
	auto &&theme = GetTheme();
	const auto &flow = GetEffectiveFlow();
	auto thickness = theme->GetSliderHandleThickness();
	auto height = theme->GetSliderHandleHeight();
	auto depth = theme->GetSliderHandleDepth();

	switch (GetAxis())
	{
		case Axis::X:
			SetSize({thickness, height, depth});
			break;
		case Axis::Y:
			SetSize({height, thickness, depth});
			break;
		case Axis::Z:
			switch (flow.Orientation)
			{
				case Orientation::Horizontal:
					SetSize({depth, height, thickness});
					break;
				case Orientation::Vertical:
					SetSize({height, depth, thickness});
					break;
			}
			break;
		default:
			throw logic_error("Internal Unicorn Error: Given invalid axis.");
	}
}

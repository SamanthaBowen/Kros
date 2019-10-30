#define BOOST_BIND_NO_PLACEHOLDERS

#include "SliderHandle.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::detail;

SliderHandle::SliderHandle
(
	shared_ptr<Source<double>> valueSource,
	shared_ptr<Sources::Source<pair<double, double>>> boundsSource
) :
	SliderControl(move(boundsSource)),
	mWrapperSource(move(valueSource))
{
}

double SliderHandle::GetValue()
{
	return mWrapperSource.GetValue();
}

double SliderHandle::GetValueNocrash()
{
	if (auto value = mWrapperSource.TryGetValue())
		return *value;
	else
		return 0;
}

void SliderHandle::SetValue(double value)
{
	mWrapperSource.SetValue(value);
}

#include <iostream>

void SliderHandle::HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle)
{
	// Z-Axis Handles Depend on Flow
	UpdateParts();
	
	cout << "CHANGED" << endl;
	SetMaterial(newStyle.Model.Material);
}

void SliderHandle::HandleThemeChanged()
{
	UpdateParts();
}

void SliderHandle::UpdateParts()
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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "SliderEndHandle.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Sources;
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

void SliderEndHandle::HandleFlowChanged(const ContentFlow &oldFlow, const ContentFlow &newFlow)
{
	// Z-Axis Handles Depend on Flow
	UpdateParts();
}

void SliderEndHandle::HandleThemeChanged()
{
	UpdateParts();
}

void SliderEndHandle::UpdateParts()
{
	auto &&theme = GetTheme();
	const auto &flow = GetFlow();
	auto thickness = theme->GetSliderHandleThickness();
	auto height = theme->GetSliderHandleHeight();
	auto depth = theme->GetSliderHandleDepth();

	switch (GetFlowAxis())
	{
		case ContentAxis::X:
			SetSize({thickness, height, depth});
			break;
		case ContentAxis::Y:
			SetSize({height, thickness, depth});
			break;
		case ContentAxis::Z:
			switch (flow.Orientation)
			{
				case ContentOrientation::Horizontal:
					SetSize({depth, height, thickness});
					break;
				case ContentOrientation::Vertical:
					SetSize({height, depth, thickness});
					break;
				case ContentOrientation::Auto:
					throw logic_error("Internal Unicorn Error: Calculated flow should not have auto orientation.");
			}
			break;
		default:
			throw logic_error("Internal Unicorn Error: Given non-physical axis.");
	}
}

#define BOOST_BIND_NO_PLACEHOLDERS

#include "SliderEndHandle.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Gestures;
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

void SliderEndHandle::HandleLayoutFlowChanged(const Layout::Flow &oldFlow, const Layout::Flow &newFlow)
{
	// Z-Axis Handles Depend on Flow
	UpdateParts();
}

void SliderEndHandle::HandleThemeChanged()
{
	UpdateParts();
	
	SetMaterials
	(
		GetTheme()->GetMaterial(Material::Regular),
		GetTheme()->GetMaterial(Material::Highlighted)
	);
}

void SliderEndHandle::UpdateParts()
{
	auto &&theme = GetTheme();
	const auto &flow = GetLayoutFlow();
	auto thickness = theme->GetSliderHandleThickness();
	auto height = theme->GetSliderHandleHeight();
	auto depth = theme->GetSliderHandleDepth();

	switch (GetAxis())
	{
		case Layout::Axis::X:
			SetSize({thickness, height, depth});
			break;
		case Layout::Axis::Y:
			SetSize({height, thickness, depth});
			break;
		case Layout::Axis::Z:
			switch (flow.Orientation)
			{
				case Layout::Orientation::Horizontal:
					SetSize({depth, height, thickness});
					break;
				case Layout::Orientation::Vertical:
					SetSize({height, depth, thickness});
					break;
				case Layout::Orientation::Auto:
					throw logic_error("Internal Unicorn Error: Calculated flow should not have auto orientation.");
			}
			break;
		default:
			throw logic_error("Internal Unicorn Error: Given non-physical axis.");
	}
}

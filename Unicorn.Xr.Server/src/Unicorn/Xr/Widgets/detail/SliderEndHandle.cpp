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

void SliderEndHandle::HandleThemeChanged()
{
	UpdateParts();
}

void SliderEndHandle::UpdateParts()
{
	auto &&theme = GetTheme();
	auto thickness = theme->GetSliderHandleThickness();
	auto height = theme->GetSliderHandleHeight();
	auto depth = theme->GetSliderHandleDepth();

	switch (GetFlowOrientation())
	{
		case ContentOrientation::Horizontal:
		default:
			SetSize({thickness, height, depth});
			break;
		case ContentOrientation::Vertical:
			SetSize({height, thickness, depth});
			break;
	}
}

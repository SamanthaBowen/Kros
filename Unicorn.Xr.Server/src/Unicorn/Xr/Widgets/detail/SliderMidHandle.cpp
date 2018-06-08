#define BOOST_BIND_NO_PLACEHOLDERS

#include "SliderMidHandle.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets::detail;

SliderMidHandle::SliderMidHandle
(
	shared_ptr<Source<pair<double, double>>> valueSource,
	shared_ptr<Source<pair<double, double>>> boundsSource
) :
	SliderHandle(move(boundsSource)),
	mWrapperSource(move(valueSource)),
	mLength(0)
{
}

pair<double, double> SliderMidHandle::GetValue()
{
	return mWrapperSource.GetValue();
}

pair<double, double> SliderMidHandle::GetValueNocrash()
{
	if (auto value = mWrapperSource.TryGetValue())
		return *value;
	else
		return {0, 0};
}

void SliderMidHandle::SetValue(pair<double, double> value)
{
	mWrapperSource.SetValue(value);
}

double SliderMidHandle::GetLength()
{
	return mLength;
}

void SliderMidHandle::SetLength(double length)
{
	mLength = length;
	UpdateParts();
}

void SliderMidHandle::HandleThemeChanged()
{
	UpdateParts();
}

void SliderMidHandle::UpdateParts()
{
	auto &&theme = GetTheme();
	const auto thickness = theme->GetSliderTrackFillingThickness();

	switch (GetFlowAxis())
	{
		case ContentAxis::X:
			SetSize({mLength, thickness, thickness});
			break;
		case ContentAxis::Y:
			SetSize({thickness, mLength, thickness});
			break;
		case ContentAxis::Z:
			SetSize({thickness, thickness, mLength});
			break;
		default:
			throw logic_error("Internal Unicorn Error: Given non-physical axis.");
	}
}

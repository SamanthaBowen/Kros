#define BOOST_BIND_NO_PLACEHOLDERS

#include "SliderMidHandle.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::detail;
using namespace Unicorn::Xr::Styling;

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

Length SliderMidHandle::GetLength()
{
	return mLength;
}

void SliderMidHandle::SetLength(Length length)
{
	mLength = length;
	UpdateParts();
}

void SliderMidHandle::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	UpdateParts();
	
	// TODO: Highlight on Grabbed Pseudotag
	SetMaterials
	(
		newStyle.Model.AccentMaterial,
		GetTheme()->GetMaterial(Xr::detail::Material::AccentHighlighted)
	);
}

void SliderMidHandle::UpdateParts()
{
	auto &&theme = GetTheme();
	const auto thickness = theme->GetSliderTrackFillingThickness();

	switch (GetAxis())
	{
		case Axis::X:
			SetSize(mLength, thickness, thickness);
			break;
		case Axis::Y:
			SetSize(thickness, mLength, thickness);
			break;
		case Axis::Z:
			SetSize(thickness, thickness, mLength);
			break;
		default:
			throw logic_error("Internal Unicorn Error: Given non-physical axis.");
	}
}

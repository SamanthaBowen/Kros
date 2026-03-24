/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#define BOOST_BIND_NO_PLACEHOLDERS

#include "SliderFilling.hpp"

#include "Kros/XrUi/detail/Theme.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::detail;
using namespace Kros::XrUi::Styling;

SliderFilling::SliderFilling
(
	shared_ptr<Source<pair<double, double>>> valueSource,
	shared_ptr<Source<pair<double, double>>> boundsSource
) :
	SliderControl(move(boundsSource)),
	mWrapperSource(move(valueSource)),
	mLength(0)
{
}

pair<double, double> SliderFilling::GetValue()
{
	return mWrapperSource.GetValue();
}

pair<double, double> SliderFilling::GetValueNocrash()
{
	if (auto value = mWrapperSource.TryGetValue())
		return *value;
	else
		return {0, 0};
}

void SliderFilling::SetValue(pair<double, double> value)
{
	mWrapperSource.SetValue(value);
}

Length SliderFilling::GetLength()
{
	return mLength;
}

void SliderFilling::SetLength(Length length)
{
	mLength = length;
	UpdateParts();
}

void SliderFilling::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	UpdateParts();
	
	SetMaterial(newStyle.Model.AccentMaterial);
}

void SliderFilling::UpdateParts()
{
	auto &&theme = GetTheme();

	// TODO: Move to SliderStyle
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
			throw logic_error("Internal Kros Error: Given non-physical axis.");
	}
}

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

#include "Kros/XrUi/detail/Theme.hpp"
#include "SliderHandle.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::detail;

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

void SliderHandle::HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle)
{
	// Z-Axis Handles Depend on Flow
	UpdateParts();
	
	SetMaterial(newStyle.Model.Material);
}

void SliderHandle::HandleThemeChanged()
{
	UpdateParts();
}

void SliderHandle::UpdateParts()
{
	auto &&theme = GetTheme();
	const auto &style = GetEffectiveStyle();
	const auto &flow = style.Flows.GetPreferredFlow();

	// TODO: Move to stylesheet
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
			throw logic_error("Internal Kros Error: Given invalid axis.");
	}
}

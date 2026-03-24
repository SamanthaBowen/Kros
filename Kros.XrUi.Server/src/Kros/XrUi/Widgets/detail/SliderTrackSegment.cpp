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

#include "SliderTrackSegment.hpp"

#include "Kros/XrUi/detail/Theme.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets::detail;

SliderTrackSegment::SliderTrackSegment(Axis axis) :
	Widget("Slider Track Segment"),
	mAxis(axis),
	mLength(0),
	mBack(AddChildUnowned(make_unique<Plane>(true))),
	mEdge0(AddChildUnowned(make_unique<Plane>(true))),
	mEdge1(AddChildUnowned(make_unique<Plane>(true)))
{
	SetSpecifiedStyle
	(
		StyleBlock
		{
			ModelStyleSpec
			{
				MaterialSpec::Unspecified,	// Foreground
				MaterialSpec::Inherit,		// Background
			}
		}
	);
}

/* TODO:
bool SliderTrackSegment::GetPokeTargetable() const
{
	return true;
}
*/

Axis SliderTrackSegment::GetAxis() const
{
	return mAxis;
}

void SliderTrackSegment::SetAxis(Axis axis)
{
	mAxis = axis;
	UpdateParts();
}

Geometry::Length SliderTrackSegment::GetLength() const
{
	return mLength;
}

void SliderTrackSegment::SetLength(Geometry::Length length)
{
	mLength = length;
	UpdateParts();
}

void SliderTrackSegment::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	const auto& backgroundMaterial = newStyle.Model.BackgroundMaterial;
	mBack->SetMaterial(backgroundMaterial);
	mEdge0->SetMaterial(backgroundMaterial);
	mEdge1->SetMaterial(backgroundMaterial);

	// Z-Axis Segments Depend on Flow
	UpdateParts();
}

/* TODO:
void SliderTrackSegment::HandlePokeStarted(const shared_ptr<Poke> &poke)
{
	mPokeStarted(poke);
}
*/

namespace
{
	template <typename Lhs, typename Rhs>
	auto BoostQvmMul(Lhs &&lhs, Rhs &&rhs)
	{
		return boost::qvm::operator *(forward<Lhs>(lhs), forward<Rhs>(rhs));
	}
}

void SliderTrackSegment::UpdateParts()
{
	constexpr auto zeroLength = Length::from_value(0);

	// TODO: Refactor

	const double tauDiv4 = acos(0.0);

	// TODO: Move to Style
	const auto thickness = GetTheme()->GetSliderTrackThickness();

	switch (mAxis)
	{
		case Axis::X:
			mBack->SetSize(mLength, thickness);
			mBack->SetPose({ zeroLength, zeroLength, -thickness/2 }, identity_quat<double>());
			mEdge0->SetSize(mLength, thickness);
			mEdge0->SetPose({ zeroLength, thickness/2, zeroLength }, rotx_quat(tauDiv4));
			mEdge1->SetSize(mLength, thickness);
			mEdge1->SetPose({ zeroLength, -thickness/2, zeroLength }, rotx_quat(-tauDiv4));

			SetPreferredSize(mLength, thickness, thickness);
			break;
		case Axis::Y:
			mBack->SetSize(thickness, mLength);
			mBack->SetPose({ zeroLength, zeroLength, -thickness/2 }, identity_quat<double>());
			mEdge0->SetSize(thickness, mLength);
			mEdge0->SetPose({ -thickness/2, zeroLength, zeroLength }, roty_quat(tauDiv4));
			mEdge1->SetSize(thickness, mLength);
			mEdge1->SetPose({ thickness/2, zeroLength, zeroLength }, roty_quat(-tauDiv4));

			SetPreferredSize(thickness, mLength, thickness);
			break;
		case Axis::Z:
		{
			const auto &flow = GetEffectiveFlow();
			const int8_t pld = int8_t(flow.PrimaryLinearDirection);

			switch (flow.Orientation)
			{
				case Orientation::Horizontal:
					mBack->SetSize(mLength, thickness);
					mBack->SetPose({ -pld*thickness/2, zeroLength, zeroLength }, roty_quat(pld*tauDiv4));
					mEdge0->SetSize(mLength, thickness);
					mEdge0->SetPose({ zeroLength, thickness/2, zeroLength }, BoostQvmMul(roty_quat(pld*tauDiv4), rotx_quat(tauDiv4)));
					mEdge1->SetSize(mLength, thickness);
					mEdge1->SetPose({ zeroLength, -thickness/2, zeroLength }, BoostQvmMul(roty_quat(pld*tauDiv4), rotx_quat(-tauDiv4)));
					break;
				case Orientation::Vertical:
					mBack->SetSize({thickness, mLength});
					mBack->SetPose({ zeroLength, -pld*thickness/2, zeroLength }, rotx_quat(pld*tauDiv4));
					mEdge0->SetSize({thickness, mLength});
					mEdge0->SetPose({ -thickness/2, zeroLength, zeroLength }, BoostQvmMul(rotx_quat(pld*tauDiv4), roty_quat(tauDiv4)));
					mEdge1->SetSize({thickness, mLength});
					mEdge1->SetPose({ thickness/2, zeroLength, zeroLength }, BoostQvmMul(rotx_quat(pld*tauDiv4), roty_quat(-tauDiv4)));
					break;
			}

			SetPreferredSize(thickness, thickness, mLength);
		}
			break;
	}
}

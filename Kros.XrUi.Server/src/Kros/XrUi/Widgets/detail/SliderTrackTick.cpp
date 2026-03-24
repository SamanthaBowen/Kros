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

#include "SliderTrackTick.hpp"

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

SliderTrackTick::SliderTrackTick() :
	SliderTrackTick(Axis::X)
{
}

SliderTrackTick::SliderTrackTick(Axis axis) :
	Widget("Slider Track Tick"),
	mAxis(axis),
	mWidth(Length::from_value(0)),
	mTop(AddChildUnowned(make_unique<Plane>(true))),
	mTopLeft(AddChildUnowned(make_unique<Plane>(true))),
	mTopRight(AddChildUnowned(make_unique<Plane>(true))),
	mBack(AddChildUnowned(make_unique<Plane>(true))),
	mBottomLeft(AddChildUnowned(make_unique<Plane>(true))),
	mBottomRight(AddChildUnowned(make_unique<Plane>(true))),
	mBottom(AddChildUnowned(make_unique<Plane>(true)))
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
bool SliderTrackTick::GetPokeTargetable() const
{
	return true;
}
*/

Axis SliderTrackTick::GetAxis() const
{
	return mAxis;
}

void SliderTrackTick::SetAxis(Axis axis)
{
	mAxis = axis;
	UpdateParts();
}

Length SliderTrackTick::GetWidth() const
{
	return mWidth;
}

void SliderTrackTick::SetWidth(Length width)
{
	mWidth = width;
	UpdateParts();
}

void SliderTrackTick::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	const auto& backgroundMaterial = newStyle.Model.BackgroundMaterial;
	mTop->SetMaterial(backgroundMaterial);
	mTopLeft->SetMaterial(backgroundMaterial);
	mTopRight->SetMaterial(backgroundMaterial);
	mBack->SetMaterial(backgroundMaterial);
	mBottomLeft->SetMaterial(backgroundMaterial);
	mBottomRight->SetMaterial(backgroundMaterial);
	mBottom->SetMaterial(backgroundMaterial);

	// Z-Axis Segments Depend on Flow
	UpdateParts();
}

/* TODO:
void SliderTrackTick::HandlePokeStarted(const shared_ptr<Poke> &poke)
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

void SliderTrackTick::UpdateParts()
{
	// TODO: Refactor

	constexpr auto zeroLength = Length::from_value(0);
	const double tauDiv4 = acos(0.0);

	// TODO: Move to Style
	const auto thickness = GetTheme()->GetSliderTrackThickness();
	const auto height = GetTheme()->GetSliderTrackTickHeight();

	const auto sidePieceHeight = (height - thickness)/2;
	const auto sidePiecePosition = height/2 - sidePieceHeight/2;

	switch (mAxis)
	{
		case Axis::X:
			mTop->SetSize(mWidth, thickness);
			mTop->SetPose({ zeroLength, height/2, zeroLength }, rotx_quat(tauDiv4));
			mTopLeft->SetSize(thickness, sidePieceHeight);
			mTopLeft->SetPose({ -mWidth/2, sidePiecePosition, zeroLength }, roty_quat(tauDiv4));
			mTopRight->SetSize(thickness, sidePieceHeight);
			mTopRight->SetPose({ mWidth/2, sidePiecePosition, zeroLength }, roty_quat(-tauDiv4));

			mBottom->SetSize(mWidth, thickness);
			mBottom->SetPose({zeroLength, -height/2, zeroLength}, rotx_quat(-tauDiv4));
			mBottomLeft->SetSize(thickness, sidePieceHeight);
			mBottomLeft->SetPose({-mWidth/2, -sidePiecePosition, zeroLength}, roty_quat(tauDiv4));
			mBottomRight->SetSize(thickness, sidePieceHeight);
			mBottomRight->SetPose({mWidth/2, -sidePiecePosition, zeroLength}, roty_quat(-tauDiv4));

			mBack->SetSize(mWidth, height);
			mBack->SetPose({0, 0, -thickness/2}, identity_quat<double>());

			SetPreferredSize(mWidth, height, thickness);
			break;
		case Axis::Y:
			mTop->SetSize(thickness, mWidth);
			mTop->SetPose({-height/2, zeroLength, zeroLength}, roty_quat(tauDiv4));
			mTopLeft->SetSize(sidePieceHeight, thickness);
			mTopLeft->SetPose({-sidePiecePosition, -mWidth/2, zeroLength}, rotx_quat(-tauDiv4));
			mTopRight->SetSize(sidePieceHeight, thickness);
			mTopRight->SetPose({-sidePiecePosition, mWidth/2, zeroLength}, rotx_quat(tauDiv4));

			mBottom->SetSize(thickness, mWidth);
			mBottom->SetPose({height/2, zeroLength, zeroLength}, roty_quat(-tauDiv4));
			mBottomLeft->SetSize(sidePieceHeight, thickness);
			mBottomLeft->SetPose({sidePiecePosition, -mWidth/2, zeroLength}, rotx_quat(-tauDiv4));
			mBottomRight->SetSize(sidePieceHeight, thickness);
			mBottomRight->SetPose({sidePiecePosition, mWidth/2, zeroLength}, rotx_quat(tauDiv4));

			mBack->SetSize(height, mWidth);
			mBack->SetPose({zeroLength, zeroLength, -thickness/2}, identity_quat<double>());

			SetPreferredSize(height, mWidth, thickness);
			break;
		case Axis::Z:
		{
			const auto &flow = GetEffectiveFlow();
			const int8_t pld = int8_t(flow.PrimaryLinearDirection);

			switch (flow.Orientation)
			{
				case Orientation::Horizontal:
				{
					mTop->SetSize(mWidth, thickness);
					mTop->SetPose({zeroLength, height/2, zeroLength}, BoostQvmMul(roty_quat(pld*tauDiv4), rotx_quat(tauDiv4)));
					mTopLeft->SetSize(thickness, sidePieceHeight);
					mTopLeft->SetPose({zeroLength, sidePiecePosition, -pld*mWidth/2}, BoostQvmMul(roty_quat(pld*tauDiv4), roty_quat(tauDiv4)));
					mTopRight->SetSize(thickness, sidePieceHeight);
					mTopRight->SetPose({zeroLength, sidePiecePosition, pld*mWidth/2}, BoostQvmMul(roty_quat(pld*tauDiv4), roty_quat(-tauDiv4)));

					mBottom->SetSize(mWidth, thickness);
					mBottom->SetPose({zeroLength, -height/2, zeroLength}, BoostQvmMul(roty_quat(pld*tauDiv4), rotx_quat(-tauDiv4)));
					mBottomLeft->SetSize(thickness, sidePieceHeight);
					mBottomLeft->SetPose({ zeroLength, -sidePiecePosition, -pld*mWidth/2 }, BoostQvmMul(roty_quat(pld*tauDiv4), roty_quat(tauDiv4)));
					mBottomRight->SetSize(thickness, sidePieceHeight);
					mBottomRight->SetPose({ zeroLength, -sidePiecePosition, pld*mWidth/2 }, BoostQvmMul(roty_quat(pld*tauDiv4), roty_quat(-tauDiv4)));

					mBack->SetSize(mWidth, height);
					mBack->SetPose({ -pld*thickness/2, zeroLength, zeroLength }, roty_quat(pld*tauDiv4));

					SetPreferredSize(thickness, height, mWidth);
				}
					break;
				case Orientation::Vertical:
				{
					mTop->SetSize(thickness, mWidth);
					mTop->SetPose({ -height/2, zeroLength, zeroLength}, BoostQvmMul(rotx_quat(pld*tauDiv4), roty_quat(tauDiv4)));
					mTopLeft->SetSize(sidePieceHeight, thickness);
					mTopLeft->SetPose({ -sidePiecePosition, zeroLength, -pld*mWidth/2 }, BoostQvmMul(rotx_quat(pld*tauDiv4), rotx_quat(-tauDiv4)));
					mTopRight->SetSize(sidePieceHeight, thickness);
					mTopRight->SetPose({ -sidePiecePosition, zeroLength, pld*mWidth/2 }, BoostQvmMul(rotx_quat(pld*tauDiv4), rotx_quat(tauDiv4)));

					mBottom->SetSize(thickness, mWidth);
					mBottom->SetPose({ height/2, zeroLength, zeroLength }, BoostQvmMul(rotx_quat(pld*tauDiv4), roty_quat(-tauDiv4)));
					mBottomLeft->SetSize(sidePieceHeight, thickness);
					mBottomLeft->SetPose({ sidePiecePosition, zeroLength, -pld*mWidth/2 }, BoostQvmMul(rotx_quat(pld*tauDiv4), rotx_quat(-tauDiv4)));
					mBottomRight->SetSize(sidePieceHeight, thickness);
					mBottomRight->SetPose({ sidePiecePosition, zeroLength, pld*mWidth/2 }, BoostQvmMul(rotx_quat(pld*tauDiv4), rotx_quat(tauDiv4)));

					mBack->SetSize(height, mWidth);
					mBack->SetPose({ zeroLength, -pld*thickness/2, zeroLength }, rotx_quat(pld*tauDiv4));

					SetPreferredSize(height, thickness, mWidth);
				}
					break;
			}
		}
			break;
	}
}

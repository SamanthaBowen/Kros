#include "SliderTrackTick.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::detail;

SliderTrackTick::SliderTrackTick() :
	SliderTrackTick(Layout::Axis::X)
{
}

SliderTrackTick::SliderTrackTick(Layout::Axis axis) :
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
}

/* TODO:
bool SliderTrackTick::GetPokeTargetable() const
{
	return true;
}
*/

Layout::Axis SliderTrackTick::GetAxis() const
{
	return mAxis;
}

void SliderTrackTick::SetAxis(Layout::Axis axis)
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

void SliderTrackTick::HandleThemeChanged()
{
	const auto translucentMaterial = GetTheme()->GetMaterial(Material::Translucent);
	
	mTop->SetMaterial(translucentMaterial);
	mTopLeft->SetMaterial(translucentMaterial);
	mTopRight->SetMaterial(translucentMaterial);
	mBack->SetMaterial(translucentMaterial);
	mBottomLeft->SetMaterial(translucentMaterial);
	mBottomRight->SetMaterial(translucentMaterial);
	mBottom->SetMaterial(translucentMaterial);
}

void SliderTrackTick::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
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
	const auto thickness = GetTheme()->GetSliderTrackThickness();
	const auto height = GetTheme()->GetSliderTrackTickHeight();
	const auto sidePieceHeight = (height - thickness)/2;
	const auto sidePiecePosition = height/2 - sidePieceHeight/2;

	switch (mAxis)
	{
		case Layout::Axis::X:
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

			SetSize(mWidth, height, thickness);
			break;
		case Layout::Axis::Y:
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

			SetSize(height, mWidth, thickness);
			break;
		case Layout::Axis::Z:
		{
			const auto &flow = GetLayoutFlow();
			const int8_t pld = int8_t(flow.PrimaryLinearDirection);

			switch (flow.Orientation)
			{
				case Layout::Orientation::Horizontal:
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

					SetSize(thickness, height, mWidth);
				}
					break;
				case Layout::Orientation::Vertical:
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

					SetSize(height, thickness, mWidth);
				}
					break;
				case Layout::Orientation::Auto:
					throw logic_error("Internal Unicorn Error: Calculated flow should not have auto orientation.");
			}
		}
			break;
		default:
			throw logic_error("Internal Unicorn Error: Given non-physical axis.");
	}
}

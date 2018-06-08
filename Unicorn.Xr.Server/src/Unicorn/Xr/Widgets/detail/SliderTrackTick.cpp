#include "SliderTrackTick.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets::detail;

SliderTrackTick::SliderTrackTick() :
	SliderTrackTick(ContentAxis::X)
{
}

SliderTrackTick::SliderTrackTick(Flow::ContentAxis axis) :
	Widget("Slider Track Tick"),
	mAxis(axis),
	mWidth(0),
	mTop(AddChild(yield_shared(new Plane(true)))),
	mTopLeft(AddChild(yield_shared(new Plane(true)))),
	mTopRight(AddChild(yield_shared(new Plane(true)))),
	mBack(AddChild(yield_shared(new Plane(true)))),
	mBottomLeft(AddChild(yield_shared(new Plane(true)))),
	mBottomRight(AddChild(yield_shared(new Plane(true)))),
	mBottom(AddChild(yield_shared(new Plane(true))))
{
}

/* TODO:
bool SliderTrackTick::GetPokeTargetable() const
{
	return true;
}
*/

ContentAxis SliderTrackTick::GetFlowAxis() const
{
	return mAxis;
}

void SliderTrackTick::SetFlowAxis(ContentAxis axis)
{
	mAxis = axis;
	UpdateParts();
}

double SliderTrackTick::GetWidth() const
{
	return mWidth;
}

void SliderTrackTick::SetWidth(double width)
{
	mWidth = width;
	UpdateParts();
}

void SliderTrackTick::HandleFlowChanged(const ContentFlow &oldFlow, const ContentFlow &newFlow)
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

	const double tauDiv4 = acos(0.0);
	double thickness = GetTheme()->GetSliderTrackThickness();
	double height = GetTheme()->GetSliderTrackTickHeight();
	double sidePieceHeight = (height - thickness)/2;
	double sidePiecePosition = height/2 - sidePieceHeight/2;

	switch (mAxis)
	{
		case ContentAxis::X:
			mTop->SetSize({mWidth, thickness, 0});
			mTop->SetPose({0, height/2, 0}, rotx_quat(tauDiv4));
			mTopLeft->SetSize({thickness, sidePieceHeight, 0});
			mTopLeft->SetPose({-mWidth/2, sidePiecePosition, 0}, roty_quat(tauDiv4));
			mTopRight->SetSize({thickness, sidePieceHeight, 0});
			mTopRight->SetPose({mWidth/2, sidePiecePosition, 0}, roty_quat(-tauDiv4));

			mBottom->SetSize({mWidth, thickness, 0});
			mBottom->SetPose({0, -height/2, 0}, rotx_quat(-tauDiv4));
			mBottomLeft->SetSize({thickness, sidePieceHeight, 0});
			mBottomLeft->SetPose({-mWidth/2, -sidePiecePosition, 0}, roty_quat(tauDiv4));
			mBottomRight->SetSize({thickness, sidePieceHeight, 0});
			mBottomRight->SetPose({mWidth/2, -sidePiecePosition, 0}, roty_quat(-tauDiv4));

			mBack->SetSize({mWidth, height, 0});
			mBack->SetPose({0, 0, -thickness/2});

			SetSize(mWidth, height, thickness);
			break;
		case ContentAxis::Y:
			mTop->SetSize({thickness, mWidth, 0});
			mTop->SetPose({-height/2, 0, 0}, roty_quat(tauDiv4));
			mTopLeft->SetSize({sidePieceHeight, thickness, 0});
			mTopLeft->SetPose({-sidePiecePosition, -mWidth/2, 0}, rotx_quat(-tauDiv4));
			mTopRight->SetSize({sidePieceHeight, thickness, 0});
			mTopRight->SetPose({-sidePiecePosition, mWidth/2, 0}, rotx_quat(tauDiv4));

			mBottom->SetSize({thickness, mWidth, 0});
			mBottom->SetPose({height/2, 0, 0}, roty_quat(-tauDiv4));
			mBottomLeft->SetSize({sidePieceHeight, thickness, 0});
			mBottomLeft->SetPose({sidePiecePosition, -mWidth/2, 0}, rotx_quat(-tauDiv4));
			mBottomRight->SetSize({sidePieceHeight, thickness, 0});
			mBottomRight->SetPose({sidePiecePosition, mWidth/2, 0}, rotx_quat(tauDiv4));

			mBack->SetSize({height, mWidth, 0});
			mBack->SetPose({0, 0, -thickness/2});

			SetSize(height, mWidth, thickness);
			break;
		case ContentAxis::Z:
		{
			const auto &flow = GetFlow();
			const int8_t pld = int8_t(flow.PrimaryLinearDirection);

			switch (flow.Orientation)
			{
				case ContentOrientation::Horizontal:
				{
					mTop->SetSize({mWidth, thickness, 0});
					mTop->SetPose({0, height/2, 0}, BoostQvmMul(roty_quat(pld*tauDiv4), rotx_quat(tauDiv4)));
					mTopLeft->SetSize({thickness, sidePieceHeight, 0});
					mTopLeft->SetPose({0, sidePiecePosition, -pld*mWidth/2}, BoostQvmMul(roty_quat(pld*tauDiv4), roty_quat(tauDiv4)));
					mTopRight->SetSize({thickness, sidePieceHeight, 0});
					mTopRight->SetPose({0, sidePiecePosition, pld*mWidth/2}, BoostQvmMul(roty_quat(pld*tauDiv4), roty_quat(-tauDiv4)));

					mBottom->SetSize({mWidth, thickness, 0});
					mBottom->SetPose({0, -height/2, 0}, BoostQvmMul(roty_quat(pld*tauDiv4), rotx_quat(-tauDiv4)));
					mBottomLeft->SetSize({thickness, sidePieceHeight, 0});
					mBottomLeft->SetPose({0, -sidePiecePosition, -pld*mWidth/2}, BoostQvmMul(roty_quat(pld*tauDiv4), roty_quat(tauDiv4)));
					mBottomRight->SetSize({thickness, sidePieceHeight, 0});
					mBottomRight->SetPose({0, -sidePiecePosition, pld*mWidth/2}, BoostQvmMul(roty_quat(pld*tauDiv4), roty_quat(-tauDiv4)));

					mBack->SetSize({mWidth, height, 0});
					mBack->SetPose({-pld*thickness/2, 0, 0}, roty_quat(pld*tauDiv4));

					SetSize(thickness, height, mWidth);
				}
					break;
				case ContentOrientation::Vertical:
				{
					mTop->SetSize({thickness, mWidth, 0});
					mTop->SetPose({-height/2, 0, 0}, BoostQvmMul(rotx_quat(pld*tauDiv4), roty_quat(tauDiv4)));
					mTopLeft->SetSize({sidePieceHeight, thickness, 0});
					mTopLeft->SetPose({-sidePiecePosition, 0, -pld*mWidth/2}, BoostQvmMul(rotx_quat(pld*tauDiv4), rotx_quat(-tauDiv4)));
					mTopRight->SetSize({sidePieceHeight, thickness, 0});
					mTopRight->SetPose({-sidePiecePosition, 0, pld*mWidth/2}, BoostQvmMul(rotx_quat(pld*tauDiv4), rotx_quat(tauDiv4)));

					mBottom->SetSize({thickness, mWidth, 0});
					mBottom->SetPose({height/2, 0, 0}, BoostQvmMul(rotx_quat(pld*tauDiv4), roty_quat(-tauDiv4)));
					mBottomLeft->SetSize({sidePieceHeight, thickness, 0});
					mBottomLeft->SetPose({sidePiecePosition, 0, -pld*mWidth/2}, BoostQvmMul(rotx_quat(pld*tauDiv4), rotx_quat(-tauDiv4)));
					mBottomRight->SetSize({sidePieceHeight, thickness, 0});
					mBottomRight->SetPose({sidePiecePosition, 0, pld*mWidth/2}, BoostQvmMul(rotx_quat(pld*tauDiv4), rotx_quat(tauDiv4)));

					mBack->SetSize({height, mWidth, 0});
					mBack->SetPose({0, -pld*thickness/2, 0}, rotx_quat(pld*tauDiv4));

					SetSize(height, thickness, mWidth);
				}
					break;
				case ContentOrientation::Auto:
					throw logic_error("Internal Unicorn Error: Calculated flow should not have auto orientation.");
			}
		}
			break;
		default:
			throw logic_error("Internal Unicorn Error: Given non-physical axis.");
	}
}

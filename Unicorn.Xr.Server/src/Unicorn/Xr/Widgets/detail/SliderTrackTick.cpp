#include "SliderTrackTick.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets::detail;

SliderTrackTick::SliderTrackTick() :
	SliderTrackTick(ContentAxis::X)
{
}

SliderTrackTick::SliderTrackTick(Flow::ContentAxis axis) :
	Widget("Slider Track Tick"),
	mAxis(axis),
	mWidth(0),
	mTop(AddChild(yield_shared(new Plane(Material::Inert, true)))),
	mTopLeft(AddChild(yield_shared(new Plane(Material::Inert, true)))),
	mTopRight(AddChild(yield_shared(new Plane(Material::Inert, true)))),
	mBack(AddChild(yield_shared(new Plane(Material::Inert, true)))),
	mBottomLeft(AddChild(yield_shared(new Plane(Material::Inert, true)))),
	mBottomRight(AddChild(yield_shared(new Plane(Material::Inert, true)))),
	mBottom(AddChild(yield_shared(new Plane(Material::Inert, true))))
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
			mTop->SetSize({mWidth, thickness});
			mTop->SetPose({0, height/2, 0}, rotx_quat(tauDiv4));
			mTopLeft->SetSize({thickness, sidePieceHeight});
			mTopLeft->SetPose({-mWidth/2, sidePiecePosition, 0}, roty_quat(tauDiv4));
			mTopRight->SetSize({thickness, sidePieceHeight});
			mTopRight->SetPose({mWidth/2, sidePiecePosition, 0}, roty_quat(-tauDiv4));

			mBottom->SetSize({mWidth, thickness});
			mBottom->SetPose({0, -height/2, 0}, rotx_quat(-tauDiv4));
			mBottomLeft->SetSize({thickness, sidePieceHeight});
			mBottomLeft->SetPose({-mWidth/2, -sidePiecePosition, 0}, roty_quat(tauDiv4));
			mBottomRight->SetSize({thickness, sidePieceHeight});
			mBottomRight->SetPose({mWidth/2, -sidePiecePosition, 0}, roty_quat(-tauDiv4));

			mBack->SetSize({mWidth, height});
			mBack->SetPose({0, 0, -thickness/2});

			SetSize(mWidth, height, thickness);
			break;
		case ContentAxis::Y:
			mTop->SetSize({thickness, mWidth});
			mTop->SetPose({-height/2, 0, 0}, roty_quat(tauDiv4));
			mTopLeft->SetSize({sidePieceHeight, thickness});
			mTopLeft->SetPose({-sidePiecePosition, -mWidth/2, 0}, rotx_quat(-tauDiv4));
			mTopRight->SetSize({sidePieceHeight, thickness});
			mTopRight->SetPose({-sidePiecePosition, mWidth/2, 0}, rotx_quat(tauDiv4));

			mBottom->SetSize({thickness, mWidth});
			mBottom->SetPose({height/2, 0, 0}, roty_quat(-tauDiv4));
			mBottomLeft->SetSize({sidePieceHeight, thickness});
			mBottomLeft->SetPose({sidePiecePosition, -mWidth/2, 0}, rotx_quat(-tauDiv4));
			mBottomRight->SetSize({sidePieceHeight, thickness});
			mBottomRight->SetPose({sidePiecePosition, mWidth/2, 0}, rotx_quat(tauDiv4));

			mBack->SetSize({height, mWidth});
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
					mTop->SetSize({mWidth, thickness});
					mTop->SetPose({0, height/2, 0}, BoostQvmMul(roty_quat(pld*tauDiv4), rotx_quat(tauDiv4)));
					mTopLeft->SetSize({thickness, sidePieceHeight});
					mTopLeft->SetPose({0, sidePiecePosition, -pld*mWidth/2}, BoostQvmMul(roty_quat(pld*tauDiv4), roty_quat(tauDiv4)));
					mTopRight->SetSize({thickness, sidePieceHeight});
					mTopRight->SetPose({0, sidePiecePosition, pld*mWidth/2}, BoostQvmMul(roty_quat(pld*tauDiv4), roty_quat(-tauDiv4)));

					mBottom->SetSize({mWidth, thickness});
					mBottom->SetPose({0, -height/2, 0}, BoostQvmMul(roty_quat(pld*tauDiv4), rotx_quat(-tauDiv4)));
					mBottomLeft->SetSize({thickness, sidePieceHeight});
					mBottomLeft->SetPose({0, -sidePiecePosition, -pld*mWidth/2}, BoostQvmMul(roty_quat(pld*tauDiv4), roty_quat(tauDiv4)));
					mBottomRight->SetSize({thickness, sidePieceHeight});
					mBottomRight->SetPose({0, -sidePiecePosition, pld*mWidth/2}, BoostQvmMul(roty_quat(pld*tauDiv4), roty_quat(-tauDiv4)));

					mBack->SetSize({mWidth, height});
					mBack->SetPose({-pld*thickness/2, 0, 0}, roty_quat(pld*tauDiv4));

					SetSize(thickness, height, mWidth);
				}
					break;
				case ContentOrientation::Vertical:
				{
					mTop->SetSize({thickness, mWidth});
					mTop->SetPose({-height/2, 0, 0}, BoostQvmMul(rotx_quat(pld*tauDiv4), roty_quat(tauDiv4)));
					mTopLeft->SetSize({sidePieceHeight, thickness});
					mTopLeft->SetPose({-sidePiecePosition, 0, -pld*mWidth/2}, BoostQvmMul(rotx_quat(pld*tauDiv4), rotx_quat(-tauDiv4)));
					mTopRight->SetSize({sidePieceHeight, thickness});
					mTopRight->SetPose({-sidePiecePosition, 0, pld*mWidth/2}, BoostQvmMul(rotx_quat(pld*tauDiv4), rotx_quat(tauDiv4)));

					mBottom->SetSize({thickness, mWidth});
					mBottom->SetPose({height/2, 0, 0}, BoostQvmMul(rotx_quat(pld*tauDiv4), roty_quat(-tauDiv4)));
					mBottomLeft->SetSize({sidePieceHeight, thickness});
					mBottomLeft->SetPose({sidePiecePosition, 0, -pld*mWidth/2}, BoostQvmMul(rotx_quat(pld*tauDiv4), rotx_quat(-tauDiv4)));
					mBottomRight->SetSize({sidePieceHeight, thickness});
					mBottomRight->SetPose({sidePiecePosition, 0, pld*mWidth/2}, BoostQvmMul(rotx_quat(pld*tauDiv4), rotx_quat(tauDiv4)));

					mBack->SetSize({height, mWidth});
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

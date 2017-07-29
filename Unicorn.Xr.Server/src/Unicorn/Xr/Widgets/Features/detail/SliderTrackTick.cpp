#include "SliderTrackTick.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets::Features::detail;

SliderTrackTick::SliderTrackTick() :
	SliderTrackTick(ContentOrientation::Horizontal)
{
}

SliderTrackTick::SliderTrackTick(Flow::ContentOrientation orientation) :
	Entity("Slider Track Tick"),
	mOrientation(orientation),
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

vec<double, 3> SliderTrackTick::GetSize()
{
	double thickness = GetTheme()->GetSliderTrackThickness();
	double height = GetTheme()->GetSliderTrackTickHeight();

	switch (mOrientation)
	{
		case ContentOrientation::Horizontal:
		default:
			return {mWidth, height, thickness};
		case ContentOrientation::Vertical:
			return {height, mWidth, thickness};
	}
}

ContentOrientation SliderTrackTick::GetOrientation() const
{
	return mOrientation;
}

void SliderTrackTick::SetFlowOrientation(ContentOrientation orientation)
{
	mOrientation = orientation;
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

void SliderTrackTick::UpdateParts()
{
	const double tauDiv4 = acos(0.0);
	double thickness = GetTheme()->GetSliderTrackThickness();
	double height = GetTheme()->GetSliderTrackTickHeight();
	double sidePieceHeight = (height - thickness)/2;
	double sidePiecePosition = height/2 - sidePieceHeight/2;

	switch (mOrientation)
	{
		case ContentOrientation::Horizontal:
		default:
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
			break;
		case ContentOrientation::Vertical:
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
			break;
	}
}

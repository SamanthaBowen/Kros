#include "SliderTrackSegment.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets::detail;

SliderTrackSegment::SliderTrackSegment(Flow::ContentOrientation orientation) :
	Widget("Slider Track Segment"),
	mOrientation(orientation),
	mLength(0),
	mBack(AddChild(yield_shared(new Plane(true)))),
	mEdge0(AddChild(yield_shared(new Plane(true)))),
	mEdge1(AddChild(yield_shared(new Plane(true))))
{
}

bool SliderTrackSegment::GetGrabTargetable() const
{
	// TODO: Should Tick be Grab Targetable?
	return false;
}

ContentOrientation SliderTrackSegment::GetFlowOrientation() const
{
	return mOrientation;
}

void SliderTrackSegment::SetFlowOrientation(ContentOrientation orientation)
{
	mOrientation = orientation;
	UpdateParts();
}

double SliderTrackSegment::GetLength() const
{
	return mLength;
}

void SliderTrackSegment::SetLength(double length)
{
	mLength = length;
	UpdateParts();
}

void SliderTrackSegment::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	mGrabStarted(grab);
}

void SliderTrackSegment::UpdateParts()
{
	const double tauDiv4 = acos(0.0);
	double thickness = GetTheme()->GetSliderTrackThickness();

	switch(mOrientation)
	{
		case ContentOrientation::Horizontal:
		default:
			mBack->SetSize({mLength, thickness, 0});
			mBack->SetPose({0, 0, -thickness/2});
			mEdge0->SetSize({mLength, thickness, 0});
			mEdge0->SetPose({0, thickness/2, 0}, rotx_quat(tauDiv4));
			mEdge1->SetSize({mLength, thickness, 0});
			mEdge1->SetPose({0, -thickness/2, 0}, rotx_quat(-tauDiv4));

			SetSize(mLength, thickness, thickness);
			break;
		case ContentOrientation::Vertical:
			mBack->SetSize({thickness, mLength, 0});
			mBack->SetPose({0, 0, -thickness/2});
			mEdge0->SetSize({thickness, mLength, 0});
			mEdge0->SetPose({-thickness/2, 0, 0}, roty_quat(tauDiv4));
			mEdge1->SetSize({thickness, mLength, 0});
			mEdge1->SetPose({thickness/2, 0, 0}, roty_quat(-tauDiv4));

			SetSize(thickness, mLength, thickness);
			break;
	}
}

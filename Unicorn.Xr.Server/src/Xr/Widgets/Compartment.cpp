#include <cmath>
#include <boost/qvm/vec_access.hpp>

#include "Containers/Container.hpp"
#include "Compartment.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Fencing;

static const double cInnerMargin = 0.02;
static const double cInnerMargin2 = 2 * cInnerMargin;

Compartment::Compartment(shared_ptr<Widget> inner) :
	Widget("Compartment"),
	mInner(AddChild(inner)),
	mFence(AddChild(yield_shared(new Fence()))),
	mAllowUserMovement()
{
	auto &&innerSize = mInner->GetSize();
	double width = X(innerSize);
	double height = Y(innerSize);
	double depth = Z(innerSize);

	AddSizeChangedHandler([this](auto &&, auto &&newSize) { HandleSizeChanged(newSize); });
	SetSize({{width + cInnerMargin2, height + cInnerMargin2, depth + cInnerMargin2}});
}

bool Compartment::GetTouchTargetable() const
{
	return true;
}

bool Compartment::GetGrabTargetable() const
{
	return true;
}

shared_ptr<Widget> Compartment::GetInnerWidget() const
{
	return mInner;
}

bool Compartment::GetFenceVisible() const
{
	return mFence->GetVisible();
}

void Compartment::SetFenceVisible(bool fenceVisible)
{
	mFence->SetVisible(fenceVisible);
}

bool Compartment::GetAllowUserMovement() const
{
	return mAllowUserMovement;
}

void Compartment::SetAllowUserMovement(bool allowUserMovement)
{
	mAllowUserMovement = allowUserMovement;
}

bool Compartment::GetGrabbed() const
{
	return mGrabs.size() > 0;
}

void Compartment::HandleTouchStarted()
{
	return mFence->SetHighlighted(true);
}

void Compartment::HandleTouchEnded()
{
	return mFence->SetHighlighted(false);
}

void Compartment::HandleGrabStarted(shared_ptr<Grab> grab)
{
	bool firstGrab = false;

	if (!mGrabs.size())
	{
		mPoseOriginalLayout = GetPose();
		firstGrab = true;
	}

	const auto &relativeGrab = make_shared<RelativeGrab>(grab, GetParent());

	mGrabs.emplace
	(
		piecewise_construct,
		make_tuple(grab),
		make_tuple
		(
			relativeGrab,
			relativeGrab->AddPoseChangedHandler
			(
				[this, grab](auto &&o, auto &&n)
				{
					HandleGrabMove(grab, o, n);
				}
			)
		)
	);

	if (firstGrab)
		mGrabbedChanged(true);
}

void Compartment::HandleGrabEnded(shared_ptr<Grab> grab)
{
	mGrabs.erase(grab);

	if (mGrabs.size() <= 0)
		mGrabbedChanged(false);
}

void Compartment::HandleSizeChanged(const vec<double, 3> &newSize)
{
	double width = X(newSize);
	double height = Y(newSize);
	double depth = Z(newSize);

	mInner->SetSize({{width - cInnerMargin2, height - cInnerMargin2, depth - cInnerMargin2}});
	mFence->SetSize({{width, height, depth}});
}

void Compartment::HandleGrabMove(shared_ptr<Grab> grab, const Pose &oldPose, const Pose &newPose)
{
	if (mAllowUserMovement && mGrabs.size() == 1)
	{
		const Pose &selfOldPose = GetPose();
		quat<double> orientationDelta = newPose.Orientation * inverse(oldPose.Orientation);

		SetPose
		(
			orientationDelta*(selfOldPose.Position - oldPose.Position) + newPose.Position,
			orientationDelta * selfOldPose.Orientation
		);
	}
}

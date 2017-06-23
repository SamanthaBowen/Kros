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

constexpr double cInnerMargin2 = 2 * Compartment::InnerMargin;

Compartment::Compartment(shared_ptr<Widget> inner) :
	Widget("Compartment"),
	mInner(inner),
	mFence(AddChild(yield_shared(new Fence()))),
	mAllowUserMovement()
{
	AddSizeChangedHandler([this](auto &&, auto &&newSize) { HandleSizeChanged(newSize); });

	mInnerPoseChangedConnection = mInner->AddPoseChangedHandler([this](auto &&o, auto &&n) { HandleInnerPoseChanged(n); });
	mInnerSizeChangedConnection = mInner->AddSizeChangedHandler([this](auto &&o, auto &&n) { HandleInnerSizeChanged(n); });

	HandleInnerPoseChanged(mInner->GetPose());
	HandleInnerSizeChanged(mInner->GetSize());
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

	mFence->SetSize({{width, height, depth}});
}

void Compartment::HandleInnerPoseChanged(const Pose &newInnerPose)
{
	SetPose(newInnerPose);
}

void Compartment::HandleInnerSizeChanged(const boost::qvm::vec<double, 3> &newInnerSize)
{
	SetSize(newInnerSize + vec<double, 3>{{cInnerMargin2, cInnerMargin2, cInnerMargin2}});
}

void Compartment::HandleGrabMove(shared_ptr<Grab> grab, const Pose &oldPose, const Pose &newPose)
{
	if (mAllowUserMovement && mGrabs.size() == 1)
	{
		const Pose &innerOldPose = mInner->GetPose();
		quat<double> orientationDelta = newPose.Orientation * inverse(oldPose.Orientation);

		mInner->SetPose
		(
			orientationDelta*(innerOldPose.Position - oldPose.Position) + newPose.Position,
			orientationDelta * innerOldPose.Orientation
		);
	}
}

#include "Compartment.hpp"

#include <cmath>
#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/swizzle.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/map_mat_vec.hpp>

#include "Unicorn/Xr/detail/Theme.hpp"
#include "Unicorn/Xr/Widgets/Fencing/Fence.hpp"

using namespace std;
using boost::make_optional;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Fencing;

Compartment::Compartment(shared_ptr<Widget> inner, shared_ptr<Fence> fence) :
	Widget("Compartment"),
	mInner(inner),
	mFence(AddChild(fence)),
	mAllowUserMovement(),
	mAllowUserResizing()
{
	mInnerPoseChangedConnection = mInner->AddPoseChangedHandler([this](auto &&o, auto &&n) { HandleInnerPoseChanged(n); });
	mInnerSizeChangedConnection = mInner->AddSizeChangedHandler([this](auto &&o, auto &&n) { HandleInnerSizeChanged(n); });

	HandleInnerPoseChanged(mInner->GetPose());
	HandleInnerSizeChanged(mInner->GetSize());

	mFencePieceGrabChangedConnection =
		mFence->AddPieceGrabChangedHandler
		(
			[this](auto &&g, auto &&b)
			{
				if (b)
					HandleGrabStartedImpl(g);
				else
					HandleGrabEndedImpl(g);
			}
		);
}

bool Compartment::GetTouchTargetable() const
{
	return true;
}

bool Compartment::GetGrabTargetable() const
{
	return mAllowUserMovement || mAllowUserResizing;
}

shared_ptr<Widget> Compartment::GetInnerWidget() const
{
	return mInner;
}

bool Compartment::GetFenceVisible() const
{
	return mFence->GetSpecifiedVisible();
}

void Compartment::SetFenceVisible(bool fenceVisible)
{
	mFence->SetVisible(fenceVisible);

	if (mInner->GetIsAutoSized())
	{
		auto autoSizing = mInner->GetAutoSizing();
		auto sizeNonauto = GetSize() - GetMarginSizeDelta() - GetPaddingSizeDelta();

		mInner->SetSize
		(
			X(autoSizing) ? boost::none : make_optional(X(sizeNonauto)),
			Y(autoSizing) ? boost::none : make_optional(Y(sizeNonauto)),
			Z(autoSizing) ? boost::none : make_optional(Z(sizeNonauto))
		);
	}
	else
		mInner->SetSize(GetSize() - GetMarginSizeDelta() - GetPaddingSizeDelta());
}

bool Compartment::GetAllowUserMovement() const
{
	return mAllowUserMovement;
}

void Compartment::SetAllowUserMovement(bool allowUserMovement)
{
	mAllowUserMovement = allowUserMovement;
}

bool Compartment::GetAllowUserResizing() const
{
	return mAllowUserResizing;
}

void Compartment::SetAllowUserResizing(bool allowUserResizing)
{
	mAllowUserResizing = allowUserResizing;
}

bool Compartment::GetGrabbed() const
{
	return mGrabs.size() > 0;
}

boost::qvm::vec<double, 3> Compartment::GetPadding() const
{
	auto padding = GetTheme()->GetInnerMargin();

	return {padding, padding, padding};
}

boost::qvm::vec<double, 3> Compartment::GetPaddingSizeDelta() const
{
	if (mFence->GetSpecifiedVisible())
	{
		auto padding2 = 2 * GetTheme()->GetInnerMargin();

		return {padding2, padding2, padding2};
	}
	else
		return {0.0, 0.0, 0.0};
}

boost::qvm::vec<double, 3> Compartment::GetMargin() const
{
	auto margin = GetTheme()->GetFenceCornerThickness() / 2;

	return {margin, margin, margin};
}

boost::qvm::vec<double, 3> Compartment::GetMarginSizeDelta() const
{
	auto margin2 = GetTheme()->GetFenceCornerThickness();

	return {margin2, margin2, margin2};
}

void Compartment::HandleTouchStarted(const shared_ptr<Touch> &touch)
{
	return mFence->SetHighlighted(GetIsBeingTouched());
}

void Compartment::HandleTouchEnded(const shared_ptr<Touch> &touch)
{
	return mFence->SetHighlighted(GetIsBeingTouched());
}

void Compartment::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	HandleGrabStartedImpl(grab);
}

void Compartment::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
	HandleGrabEndedImpl(grab);
}

void Compartment::HandleGrabStartedImpl(const shared_ptr<Grab> &grab)
{
	// Throw out grab unless contained by grabbable fence piece or proper fitting in compartment.
	if (grab->GetTarget().get() == this)
	{
		const auto &arrangementSize = GetSize() - GetMarginSizeDelta();

		if (!Box(GetAbsolutePose(), arrangementSize).Contains(grab->GetSphere()))
			return;
	}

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

void Compartment::HandleGrabEndedImpl(const shared_ptr<Grab> &grab)
{
	mGrabs.erase(grab);

	if (mGrabs.size() <= 0)
		mGrabbedChanged(false);
}

void Compartment::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	mFence->SetSize(newSize);
}

void Compartment::HandleInnerPoseChanged(const Pose &newInnerPose)
{
	SetPose(newInnerPose);
}

void Compartment::HandleInnerSizeChanged(const boost::qvm::vec<double, 3> &newInnerSize)
{
	auto paddingMargin2 = GetPaddingSizeDelta() + GetMarginSizeDelta();

	SetSize(newInnerSize + paddingMargin2);
}

void Compartment::HandleGrabMove(shared_ptr<Grab> grab, const Pose &oldPose, const Pose &newPose)
{
	const Pose innerOldPose = mInner->GetPose();

	if (mAllowUserMovement && mGrabs.size() == 1)
	{
		quat<double> orientationDelta = newPose.Orientation * inverse(oldPose.Orientation);

		mInner->SetPose
		(
			orientationDelta*(innerOldPose.Position - oldPose.Position) + newPose.Position,
			orientationDelta * innerOldPose.Orientation
		);
	}
	else if (mGrabs.size() == 2)
	{
		shared_ptr<Grab> otherGrab;

		for (const auto &grabCannidate : mGrabs)
		{
			if (grabCannidate.first != grab)
			{
				otherGrab = grabCannidate.first;
				break;
			}
		}

		const Pose &other = mGrabs.at(otherGrab).Relative->GetPose();

		if (mAllowUserMovement && mAllowUserResizing)
		{
			const auto &gci0 = mFence->GetCornerInfo(grab->GetTarget());
			const auto &gci1 = mFence->GetCornerInfo(otherGrab->GetTarget());

			if (gci0 && gci1)
			{
				vec<bool, 3> gcir;
				X(gcir) = X(*gci0) xor X(*gci1);
				Y(gcir) = Y(*gci0) xor Y(*gci1);
				Z(gcir) = Z(*gci0) xor Z(*gci1);

				/*
				quat<double> orientationDelta;
				const auto &v0 = oldPose.Position - other.Position;
				const auto &v1 = newPose.Position - other.Position;

				const auto &crossed = cross(v0, v1);
				X(orientationDelta) = X(crossed);
				Y(orientationDelta) = Y(crossed);
				Z(orientationDelta) = Z(crossed);
				S(orientationDelta) = sqrt(mag_sqr(v0) * mag_sqr(v1)) + dot(v0, v1);

				// Canceling
				quat<double> canceling;
				{
					const auto &innerOldOrientationInverse = inverse(innerOldPose.Orientation);

					vec<double, 3> v0r = innerOldOrientationInverse * v0;
					X(v0r) = (X(gcir) == !(Y(gcir))) && (X(gcir) == !(Z(gcir))) ? 0 : X(v0r);
					Y(v0r) = (Y(gcir) == !(X(gcir))) && (Y(gcir) == !(Z(gcir))) ? 0 : Y(v0r);
					Z(v0r) = (Z(gcir) == !(X(gcir))) && (Z(gcir) == !(Y(gcir))) ? 0 : Z(v0r);
					v0r = innerOldPose.Orientation * v0r;

					vec<double, 3> v1r = innerOldOrientationInverse * v1;
					X(v1r) = (X(gcir) == !(Y(gcir))) && (X(gcir) == !(Z(gcir))) ? 0 : X(v1r);
					Y(v1r) = (Y(gcir) == !(X(gcir))) && (Y(gcir) == !(Z(gcir))) ? 0 : Y(v1r);
					Z(v1r) = (Z(gcir) == !(X(gcir))) && (Z(gcir) == !(Y(gcir))) ? 0 : Z(v1r);
					v1r = innerOldPose.Orientation * v1r;

					const auto &crossedR = cross(v0r, v1r);
					X(canceling) = X(crossedR);
					Y(canceling) = Y(crossedR);
					Z(canceling) = Z(crossedR);
					S(canceling) = sqrt(mag_sqr(v0r) * mag_sqr(v1r)) + dot(v0r, v1r);

					if (mag_sqr(canceling) != 0)
						normalize(canceling);
					else
						canceling = identity_quat<double>();
				}

				if (mag_sqr(orientationDelta) != 0)
					orientationDelta = normalized(orientationDelta);
				else
					orientationDelta = identity_quat<double>();

				orientationDelta = inverse(canceling) * orientationDelta;

				mInner->SetPose
				(
					orientationDelta*(innerOldPose.Position - other.Position) + other.Position,
					orientationDelta * innerOldPose.Orientation
				);
				*/

				const Pose innerPose = mInner->GetPose();
				const auto &innerOrientationInverse = inverse(innerPose.Orientation);

				auto distanceNew = (innerOrientationInverse * (newPose.Position - other.Position));
				auto distanceOld = (innerOrientationInverse * (oldPose.Position - other.Position));
				auto strech = distanceNew - distanceOld;

				X(distanceNew) = abs(X(distanceNew));
				Y(distanceNew) = abs(Y(distanceNew));
				Z(distanceNew) = abs(Z(distanceNew));
				X(distanceOld) = abs(X(distanceOld));
				Y(distanceOld) = abs(Y(distanceOld));
				Z(distanceOld) = abs(Z(distanceOld));

				X(strech) = X(gcir) ? X(strech) : 0;
				Y(strech) = Y(gcir) ? Y(strech) : 0;
				Z(strech) = Z(gcir) ? Z(strech) : 0;

				mInner->SetPose
				(
					innerPose.Position + (innerPose.Orientation * strech/2),
					innerPose.Orientation
				);

				auto distanceDelta = distanceNew - distanceOld;
				X(distanceDelta) = X(gcir) ? X(distanceDelta) : 0;
				Y(distanceDelta) = Y(gcir) ? Y(distanceDelta) : 0;
				Z(distanceDelta) = Z(gcir) ? Z(distanceDelta) : 0;

				vec<double, 3> size = mInner->GetSize() + distanceDelta;
				X(size) = max(0.0, X(size));
				Y(size) = max(0.0, Y(size));
				Z(size) = max(0.0, Z(size));

				mInner->SetSize(size);
				return;
			}
		}

		if (mAllowUserMovement)
		{
			quat<double> orientationDelta;
			const auto &v0 = oldPose.Position - other.Position;
			const auto &v1 = newPose.Position - other.Position;

			const auto &crossed = cross(v0, v1);
			X(orientationDelta) = X(crossed);
			Y(orientationDelta) = Y(crossed);
			Z(orientationDelta) = Z(crossed);
			S(orientationDelta) = sqrt(mag_sqr(v0) * mag_sqr(v1)) + dot(v0, v1);

			if (mag_sqr(orientationDelta) != 0)
				orientationDelta = normalized(orientationDelta);
			else
				orientationDelta = identity_quat<double>();

			mInner->SetPose
			(
				orientationDelta*(innerOldPose.Position - other.Position) + other.Position,
				orientationDelta * innerOldPose.Orientation
			);
		}

		if (mAllowUserMovement || mAllowUserResizing)
		{
			const Pose innerPose = mInner->GetPose();
			const auto &innerOrientationInverse = inverse(innerPose.Orientation);

			auto distanceDelta = mag(newPose.Position - other.Position) - mag(oldPose.Position - other.Position);

			vec<double, 3> strech = innerOrientationInverse * newPose.Position - innerOrientationInverse * other.Position;

			if (mag_sqr(strech) == 0)
				strech = innerOrientationInverse * oldPose.Position - innerOrientationInverse * other.Position;

			if (mag_sqr(strech) != 0)
				normalize(strech);

			if (mAllowUserMovement)
			{
				mInner->SetPose
				(
					innerPose.Position + (innerPose.Orientation * (distanceDelta/2 * strech)),
					innerPose.Orientation
				);
			}

			if (mAllowUserResizing)
			{
				X(strech) = abs(X(strech));
				Y(strech) = abs(Y(strech));
				Z(strech) = abs(Z(strech));
				strech *= distanceDelta;

				vec<double, 3> size = mInner->GetSize() + strech;
				X(size) = max(0.0, X(size));
				Y(size) = max(0.0, Y(size));
				Z(size) = max(0.0, Z(size));

				mInner->SetSize(size);
			}
		}
	}
}

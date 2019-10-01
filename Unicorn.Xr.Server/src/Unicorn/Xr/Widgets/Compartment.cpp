#define BOOST_BIND_NO_PLACEHOLDERS

#include "Compartment.hpp"

#include <cmath>
#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/swizzle.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/map_mat_vec.hpp>

#include "Unicorn/Xr/detail/Theme.hpp"
#include "Unicorn/Xr/Sources/WrapperDefaultSource.hpp"

#include "detail/Framing/Frame.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::detail::Framing;
using namespace Unicorn::Xr::Widgets::Containers;

Compartment::GrabInfo::GrabInfo(const shared_ptr<RelativeGrab> &relative, boost::signals2::connection &&poseChangedConnection) :
	Relative(relative),
	PoseChangedConnection(move(poseChangedConnection))
{
}

shared_ptr<Source<Layout::BoxThicknessSpec>> Compartment::CreateDefaultPaddingSource(Container *container)
{
	return make_shared<WrapperDefaultSource<Layout::BoxThicknessSpec>>(container->mDefaultPaddingSource);
}

shared_ptr<Source<Layout::BoxThicknessSpec>> Compartment::CreateDefaultMarginSource(Container *container)
{
	return make_shared<WrapperDefaultSource<Layout::BoxThicknessSpec>>(container->mDefaultMarginSource);
}

shared_ptr<Source<Layout::BoxThicknessSpec>> Compartment::CreateDefaultFramePaddingSource(Container *container)
{
	return make_shared<WrapperDefaultSource<Layout::BoxThicknessSpec>>(container->mDefaultFramePaddingSource);
}

Compartment::Compartment(Container *container, Widget *inner) :
	Widget("Compartment"),
	mInner(inner),
	mFrame(AddChildUnowned(make_unique<Frame>())),
	mAllowUserMovement(false),
	mUserResizableDimensions({ false, false, false }),
	mPaddingSource(CreateDefaultPaddingSource(container)),
	mMarginSource(CreateDefaultMarginSource(container)),
	mFramePaddingSource(CreateDefaultFramePaddingSource(container))
{
	SetFrameVisible(false);
	
	mInnerPoseChangedConnection = mInner->AddPoseChangedHandler(bind(&Compartment::HandleInnerPoseChanged, this, _2));
	mInnerSizeChangedConnection = mInner->AddSizeChangedHandler(bind(&Compartment::HandleInnerSizeChanged, this));
	mInnerSizeConstraintsChangedConnection = mInner->AddSizeConstraintsChangedHandler(bind(&Compartment::HandleInnerSizeConstraintsChanged, this, _1, _2));
	mInnerIsAutoSizedChangedConnection = mInner->AddIsAutoSizedChangedHandler(bind(&Compartment::HandleInnerIsAutoSizedChanged, this, _1, _2));

	HandleInnerPoseChanged(mInner->GetPose());
	UpdateMarginAndPadding();

	mPaddingSource.AddValueChangedHandler
	(
		[this](const auto, const auto) { UpdateMarginAndPadding(); }
	);
	
	mMarginSource.AddValueChangedHandler
	(
		[this](const auto, const auto) { UpdateMarginAndPadding(); }
	);
	
	mFramePaddingSource.AddValueChangedHandler
	(
		[this](const auto, const auto) { UpdateMarginAndPadding(); }
	);

	mFrame->AddSizeDeltaChangedHandler
	(
		[this](const auto)
		{
			UpdateSize();
			UpdateSizeConstraints();
		}
	);
	
	mFrame->AddPieceGrabChangedHandler
	(
		[this](auto &&g, auto &&b)
		{
			if (b)
				HandleGrabStartedImpl(g);
			else
				HandleGrabEndedImpl(g);
		}
	);

	mFrame->AddFenceIsBeingTouchedChangedHandler
	(
		[this](auto o, auto n)
		{
			//mFrame->SetIsHighlighted(n);
		}
	);
}

Compartment::~Compartment()
{
}

bool Compartment::GetTouchTargetable() const
{
	return true;
}

bool Compartment::GetGrabTargetable() const
{
	return
		mAllowUserMovement ||
		X(mUserResizableDimensions) ||
		Y(mUserResizableDimensions) ||
		Z(mUserResizableDimensions);
}

Widget *Compartment::GetInnerWidget() const
{
	return mInner;
}

bool Compartment::GetFrameVisible() const
{
	return mFrame->GetSpecifiedVisible();
}

void Compartment::SetFrameVisible(bool frameVisible)
{
	mFrame->SetSpecifiedVisible(frameVisible);
	
	UpdateMarginAndPadding();
}

bool Compartment::GetAllowUserMovement() const
{
	return mAllowUserMovement;
}

void Compartment::SetAllowUserMovement(bool allowUserMovement)
{
	mAllowUserMovement = allowUserMovement;
}

boost::qvm::vec<bool, 3> Compartment::GetUserResizableDimensions() const
{
	return mUserResizableDimensions;
}

void Compartment::SetUserResizableDimensions(const boost::qvm::vec<bool, 3> &userResizableDimensions)
{
	mUserResizableDimensions = userResizableDimensions;
}

bool Compartment::GetGrabbed() const
{
	return mGrabs.size() > 0;
}

Layout::BoxThicknessSpec Compartment::GetPadding() const
{
	return mPaddingSource.GetValue();
}

Layout::BoxThicknessSpec Compartment::GetMargin() const
{
	return mMarginSource.GetValue();
}

Layout::BoxThicknessSpec Compartment::GetFramePadding() const
{
	return mFramePaddingSource.GetValue();
}

vec<Length, 3> Compartment::GetInnerPositionDelta() const
{
	const auto flow = GetLayoutFlow();
	
	vec<Length, 3> centerDelta =
		GetPadding().Calculate(flow).GetCenterDelta() +
		GetMargin().Calculate(flow).GetCenterDelta();
	
	if (GetFrameVisible())
		centerDelta += GetFramePadding().Calculate(flow).GetCenterDelta();
	
	return GetOrientation() * centerDelta;
}

vec<Length, 3> Compartment::GetSizeDelta() const
{
	const auto flow = GetLayoutFlow();
	
	vec<Length, 3> sizeDelta =
		GetPadding().Calculate(flow).GetSizeDelta() +
		GetMargin().Calculate(flow).GetSizeDelta();
	
	if (GetFrameVisible())
		sizeDelta += GetFramePadding().Calculate(flow).GetSizeDelta() + mFrame->GetSizeDelta();
	
	return sizeDelta;
}

void Compartment::HandleThemeChanged()
{
	UpdateSize();
	UpdateSizeConstraints();
}

void Compartment::HandleTouchStarted(const shared_ptr<Touch> &touch)
{
	//mFrame->SetHighlighted(GetIsBeingTouched());
}

void Compartment::HandleTouchEnded(const shared_ptr<Touch> &touch)
{
	//mFrame->SetHighlighted(GetIsBeingTouched());
}

void Compartment::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	// We're disabling grabbing by any means other than the fencing.
	//HandleGrabStartedImpl(grab);
}

void Compartment::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
	HandleGrabEndedImpl(grab);
}

void Compartment::HandleGrabStartedImpl(const shared_ptr<Grab> &grab)
{
	// TODO: If margins are ever implemented again, check if grab is inside arrangement size or inside fence piece.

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
	if (mGrabs.erase(grab) and (mGrabs.size() <= 0))
		mGrabbedChanged(false);
}

void Compartment::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	vec<Length, 3> totalPaddingSizeDelta = GetPadding().Calculate(GetLayoutFlow()).GetSizeDelta();
	
	if (GetFrameVisible())
		totalPaddingSizeDelta += GetFramePadding().Calculate(GetLayoutFlow()).GetSizeDelta();
	
	mFrame->SetInnerSize(mInner->GetSize() + totalPaddingSizeDelta);
}

void Compartment::HandleLayoutFlowChanged(const Layout::Flow &oldLayoutFlow, const Layout::Flow &newLayoutFlow)
{
	UpdateMarginAndPadding();
}

void Compartment::HandleInnerPoseChanged(const Pose &newInnerPose)
{
	SetPose(newInnerPose.Position - GetInnerPositionDelta(), newInnerPose.Orientation);
}

void Compartment::HandleInnerSizeChanged()
{
	UpdateSize();
}

void Compartment::HandleInnerSizeConstraintsChanged(const SizeConstraints &oldSizeConstraints, const SizeConstraints &newSizeConstraints)
{
	UpdateSizeConstraints();
}

void Compartment::HandleInnerIsAutoSizedChanged(bool oldIsAutoSized, bool newIsAutoSized)
{
	mInnerIsAutoSizedChanged(oldIsAutoSized, newIsAutoSized);
}

void Compartment::HandleGrabMove(shared_ptr<Grab> grab, const Pose &oldPose, const Pose &newPose)
{
	const Pose innerOldPose = mInner->GetPose();

	if (mAllowUserMovement && mGrabs.size() == 1)
	{
		quat<double> orientationDelta = newPose.Orientation * inverse(oldPose.Orientation);

		mInner->SetPoseInternal
		(
			Pose
			(
				orientationDelta*(innerOldPose.Position - oldPose.Position) + newPose.Position,
				orientationDelta * innerOldPose.Orientation
			)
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

		if
		(
			mAllowUserMovement and
			(X(mUserResizableDimensions) or Y(mUserResizableDimensions) or Z(mUserResizableDimensions))
		)
		{
			const auto &gci0 = mFrame->GetCornerInfo(grab->GetTarget());
			const auto &gci1 = mFrame->GetCornerInfo(otherGrab->GetTarget());

			if (gci0 && gci1)
			{
				const vec<bool, 3> resizeDimensions
				{
					X(mUserResizableDimensions) and (X(*gci0) xor X(*gci1)),
					Y(mUserResizableDimensions) and (Y(*gci0) xor Y(*gci1)),
					Z(mUserResizableDimensions) and (Z(*gci0) xor Z(*gci1))
				};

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

				X(strech) = X(resizeDimensions) ? X(strech) : 0;
				Y(strech) = Y(resizeDimensions) ? Y(strech) : 0;
				Z(strech) = Z(resizeDimensions) ? Z(strech) : 0;

				mInner->SetPoseInternal
				(
					Pose
					(
						innerPose.Position + (innerPose.Orientation * strech/2),
						innerPose.Orientation
					)
				);

				auto distanceDelta = distanceNew - distanceOld;
				X(distanceDelta) = X(resizeDimensions) ? X(distanceDelta) : 0;
				Y(distanceDelta) = Y(resizeDimensions) ? Y(distanceDelta) : 0;
				Z(distanceDelta) = Z(resizeDimensions) ? Z(distanceDelta) : 0;

				auto size = mInner->GetSize() + distanceDelta;

				mInner->SetSizeInternal(size);
				return;
			}
		}

		if (mAllowUserMovement)
		{
			quat<double> orientationDelta;
			const auto v0 = (oldPose.Position - other.Position) / si::meters;
			const auto v1 = (newPose.Position - other.Position) / si::meters;

			const auto &crossed = cross(v0, v1);
			X(orientationDelta) = X(crossed);
			Y(orientationDelta) = Y(crossed);
			Z(orientationDelta) = Z(crossed);
			S(orientationDelta) = sqrt(mag_sqr(v0) * mag_sqr(v1)) + dot(v0, v1);

			if (mag_sqr(orientationDelta) != 0)
				orientationDelta = normalized(orientationDelta);
			else
				orientationDelta = identity_quat<double>();

			mInner->SetPoseInternal
			(
				Pose
				(
					orientationDelta*(innerOldPose.Position - other.Position) + other.Position,
					orientationDelta * innerOldPose.Orientation
				)
			);
		}

		if
		(
			mAllowUserMovement or
			(X(mUserResizableDimensions) or Y(mUserResizableDimensions) or Z(mUserResizableDimensions))
		)
		{
			const Pose innerPose = mInner->GetPose();
			const auto &innerOrientationInverse = inverse(innerPose.Orientation);

			const auto relativeNewPosition = newPose.Position - other.Position;
			const auto relativeOldPosition = oldPose.Position - other.Position;
			const auto distanceDelta = mag(relativeNewPosition) - mag(relativeOldPosition);

			vec<double, 3> strechDir =
				(innerOrientationInverse * newPose.Position - innerOrientationInverse * other.Position)
					/ si::meters;

			if (mag_sqr(strechDir) == 0)
			{
				strechDir =
					(innerOrientationInverse * oldPose.Position - innerOrientationInverse * other.Position)
						/ si::meters;
			}

			if (mag_sqr(strechDir) != 0)
				normalize(strechDir);

			if (mAllowUserMovement)
			{
				mInner->SetPoseInternal
				(
					Pose
					(
						innerPose.Position + (innerPose.Orientation * (distanceDelta/2 * strechDir)),
						innerPose.Orientation
					)
				);
			}

			{
				const vec<Length, 3> relativeNewPositionMasked
				{
					X(mUserResizableDimensions) ? X(innerOrientationInverse * relativeNewPosition) : 0,
					Y(mUserResizableDimensions) ? Y(innerOrientationInverse * relativeNewPosition) : 0,
					Z(mUserResizableDimensions) ? Z(innerOrientationInverse * relativeNewPosition) : 0
				};

				const vec<Length, 3> relativeOldPositionMasked
				{
					X(mUserResizableDimensions) ? X(innerOrientationInverse * relativeOldPosition) : 0,
					Y(mUserResizableDimensions) ? Y(innerOrientationInverse * relativeOldPosition) : 0,
					Z(mUserResizableDimensions) ? Z(innerOrientationInverse * relativeOldPosition) : 0
				};

				X(strechDir) = X(mUserResizableDimensions) ? abs(X(strechDir)) : 0;
				Y(strechDir) = Y(mUserResizableDimensions) ? abs(Y(strechDir)) : 0;
				Z(strechDir) = Z(mUserResizableDimensions) ? abs(Z(strechDir)) : 0;

				if (mag_sqr(strechDir) != 0)
					normalize(strechDir);

				auto strech = (mag(relativeNewPositionMasked) - mag(relativeOldPositionMasked)) * strechDir;

				const auto size = mInner->GetSize() + strech;

				mInner->SetSizeInternal(size);
			}
		}
	}
}

void Compartment::UpdateSize()
{
	SetSize(mInner->GetSize() + GetSizeDelta());
}

void Compartment::UpdateSizeConstraints()
{
	SetSizeConstraints(mInner->GetSizeConstraints() + GetSizeDelta());
}

void Compartment::UpdateMarginAndPadding()
{
	const auto pose = GetPose();
	
	mInner->SetPoseInternal(Pose(pose.Position + GetInnerPositionDelta(), pose.Orientation));
	
	UpdateSize();
	UpdateSizeConstraints();
}

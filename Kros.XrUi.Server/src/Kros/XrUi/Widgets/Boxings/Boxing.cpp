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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "Boxing.hpp"

#include <cmath>
#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/swizzle.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/map_mat_vec.hpp>

#include "Kros/XrUi/detail/Theme.hpp"
#include "Kros/XrUi/Sources/WrapperDefaultSource.hpp"
#include "Kros/XrUi/Widgets/Widget.hpp"

#include "BoxingFrame.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils::Geometry;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;

Boxing::GrabInfo::GrabInfo(boost::signals2::connection &&rootPoseChangedConnection) :
	RootPoseChangedConnection(move(rootPoseChangedConnection))
{
}

Boxing::Boxing(Widget *inner) :
	SimpleUiElement("\"" + inner->GetName() + "\"'s Boxing"),
	mInner(inner),
	mFrame(AddChildUnowned(make_unique<BoxingFrame>())),
	mAllowUserMovement(false),
	mResizability(false, false, false)
{
	SetAllowUserMovement(false);
	
	SetSpecifiedStyle
	(
		StyleBlock
		{
			LayoutStyleSpec { BoxThicknessSpec::Inherit, BoxThicknessSpec::Inherit, FramingSpec::Inherit },
			BoxingStyleSpec::Inherit
		}
	);

	mFrame->SetSpecifiedStyle
	(
		StyleBlock
		{
			LayoutStyleSpec { BoxThicknessSpec::Inherit, BoxThicknessSpec::Inherit, FramingSpec::Inherit },
			BoxingStyleSpec::Inherit
		}
	);

	mInnerStyleEffectiveIsPresentedChangedConnection =
		mInner->AddEffectiveIsPresentedChangedHandler(bind(&Boxing::HandleInnerEffectiveIsPresentedChanged, this, _1));
	mInnerStyleEffectiveChangedConnection = mInner->AddEffectiveStyleChangedHandler(bind(&Boxing::HandleInnerEffectiveStyleChanged, this, _1, _2));

	UpdateBoxing();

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
}

Boxing::~Boxing()
{
}

bool Boxing::GetTouchTargetableImpl() const
{
	return true;
}

bool Boxing::GetGrabTargetableImpl() const
{
	return false;
	/*
	return
		mAllowUserMovement or
		X(mResizability) or
		Y(mResizability) or
		Z(mResizability);
	*/
}

Widget *Boxing::GetInnerWidget() const
{
	return mInner;
}

bool Boxing::GetAllowUserMovement() const
{
	return mAllowUserMovement;
}

void Boxing::SetAllowUserMovement(bool allowUserMovement)
{
	mAllowUserMovement = allowUserMovement;
}

bool Boxing::GetGrabbed() const
{
	return mGrabs.size() > 0;
}

vec<Length, 3> Boxing::GetInnerPositionDelta() const
{
	return mInnerPositionDelta;
}

vec<Length, 3> Boxing::GetSizeDelta() const
{
	return mSizeDelta;
}

void Boxing::HandleTouchStarted(const shared_ptr<Touch> &touch)
{
	//mFrame->SetHighlighted(GetIsBeingTouched());
}

void Boxing::HandleTouchEnded(const shared_ptr<Touch> &touch)
{
	//mFrame->SetHighlighted(GetIsBeingTouched());
}

void Boxing::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	// We're disabling grabbing by any means other than the fencing.
	//HandleGrabStartedImpl(grab);
}

void Boxing::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
	HandleGrabEndedImpl(grab);
}

void Boxing::HandleGrabStartedImpl(const shared_ptr<Grab> &grab)
{
	// TODO: If margins are ever implemented again, check if grab is inside arrangement size or inside fence piece.

	bool firstGrab = false;

	if (!mGrabs.size())
		firstGrab = true;

	mGrabs.emplace
	(
		piecewise_construct,
		make_tuple(grab),
		make_tuple
		(
			grab->AddPoseChangedHandler
			(
				grab->GetRoot()->GetSpace(),
				[this, grab](auto &&o, auto &&n)
				{
					// HACK: If there is no spatial relation, use default pose.
					HandleGrabMove(grab, o.value_or(Pose()), n.value_or(Pose()));
				}
			)
		)
	);

	if (firstGrab)
		mGrabbedChanged(true);
}

void Boxing::HandleGrabEndedImpl(const shared_ptr<Grab> &grab)
{
	if (mGrabs.erase(grab) and (mGrabs.size() <= 0))
		mGrabbedChanged(false);
}

void Boxing::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	const auto innerSize = GetSize() - mSizeDelta;

	mFrame->SetInnerSize(innerSize);
}

void Boxing::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	UpdateBoxing();
}

void Boxing::HandleInnerEffectiveIsPresentedChanged(bool newEffectiveIsPresented)
{
	SetSpecifiedIsPresented(newEffectiveIsPresented);
}

void Boxing::HandleInnerEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	UpdateBoxing();
	mResizability = newStyle.Layout.Resizability;
}

void Boxing::HandleGrabMove(shared_ptr<Grab> grab, const Pose &grabOldRootPose, const Pose &grabNewRootPose)
{
	const Pose oldAbsolutePose = mInner->GetArrangementAbsolutePose();

	if (mAllowUserMovement && mGrabs.size() == 1)
	{
		quat<double> orientationDelta = grabNewRootPose.Orientation * inverse(grabOldRootPose.Orientation);

		mInner->SetArrangementAbsolutePoseInternal
		(
			{
				orientationDelta*(oldAbsolutePose.Position - grabOldRootPose.Position) + grabNewRootPose.Position,
				orientationDelta * oldAbsolutePose.Orientation
			}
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

		// HACK: If there is no spatial relation, just use default pose.
		const Pose &other = otherGrab->GetPoseRelativeTo(otherGrab->GetRoot()->GetSpace()).value_or(Pose());

		if
		(
			mAllowUserMovement and
			(mResizability.X() or mResizability.Y() or mResizability.Z())
		)
		{
			const auto &gci0 = mFrame->GetCornerInfo(grab->GetTarget());
			const auto &gci1 = mFrame->GetCornerInfo(otherGrab->GetTarget());

			if (gci0 && gci1)
			{
				const Vec3<bool> resizeDimensions
				{
					mResizability.X() and (X(*gci0) xor X(*gci1)),
					mResizability.Y() and (Y(*gci0) xor Y(*gci1)),
					mResizability.Z() and (Z(*gci0) xor Z(*gci1))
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

				const auto &oldOrientationInverse = inverse(oldAbsolutePose.Orientation);

				auto distanceNew = (oldOrientationInverse * (grabNewRootPose.Position - other.Position));
				auto distanceOld = (oldOrientationInverse * (grabOldRootPose.Position - other.Position));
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

				mInner->SetArrangementAbsolutePoseInternal(oldAbsolutePose.OffsetBy(strech/2));

				auto distanceDelta = distanceNew - distanceOld;
				X(distanceDelta) = X(resizeDimensions) ? X(distanceDelta) : 0;
				Y(distanceDelta) = Y(resizeDimensions) ? Y(distanceDelta) : 0;
				Z(distanceDelta) = Z(resizeDimensions) ? Z(distanceDelta) : 0;

				mInner->SetSpecifiedSize(mInner->GetSize() + distanceDelta);
				return;
			}
		}

		if (mAllowUserMovement)
		{
			quat<double> orientationDelta;
			const auto v0 = (grabOldRootPose.Position - other.Position) / si::meters;
			const auto v1 = (grabNewRootPose.Position - other.Position) / si::meters;

			const auto &crossed = cross(v0, v1);
			X(orientationDelta) = X(crossed);
			Y(orientationDelta) = Y(crossed);
			Z(orientationDelta) = Z(crossed);
			S(orientationDelta) = sqrt(mag_sqr(v0) * mag_sqr(v1)) + dot(v0, v1);

			if (mag_sqr(orientationDelta) != 0)
				orientationDelta = normalized(orientationDelta);
			else
				orientationDelta = identity_quat<double>();

			mInner->SetArrangementAbsolutePoseInternal
			(
				{
					orientationDelta*(oldAbsolutePose.Position - other.Position) + other.Position,
					orientationDelta * oldAbsolutePose.Orientation
				}
			);
			return;
		}

		if
		(
			mAllowUserMovement or
			(X(mResizability) or Y(mResizability) or Z(mResizability))
		)
		{
			const auto &oldOrientationInverse = inverse(oldAbsolutePose.Orientation);

			const auto relativeGrabNewPosition = grabNewRootPose.Position - other.Position;
			const auto relativeGrabOldPosition = grabOldRootPose.Position - other.Position;
			const auto distanceDelta = mag(relativeGrabNewPosition) - mag(relativeGrabOldPosition);

			vec<double, 3> strechDir =
				(oldOrientationInverse * grabNewRootPose.Position - oldOrientationInverse * other.Position)
					/ si::meters;

			if (mag_sqr(strechDir) == 0)
			{
				strechDir =
					(oldOrientationInverse * grabNewRootPose.Position - oldOrientationInverse * other.Position)
						/ si::meters;
			}

			if (mag_sqr(strechDir) != 0)
				normalize(strechDir);

			if (mAllowUserMovement)
			{
				mInner->SetArrangementAbsolutePoseInternal
				(
					oldAbsolutePose.OffsetBy(distanceDelta/2 * strechDir)
				);
			}

			{
				const vec<Length, 3> relativeGrabNewPositionMasked
				{
					X(mResizability) ? X(oldOrientationInverse * relativeGrabOldPosition) : 0,
					Y(mResizability) ? Y(oldOrientationInverse * relativeGrabOldPosition) : 0,
					Z(mResizability) ? Z(oldOrientationInverse * relativeGrabOldPosition) : 0
				};

				const vec<Length, 3> relativeGrabOldPositionMasked
				{
					X(mResizability) ? X(oldOrientationInverse * relativeGrabOldPosition) : 0,
					Y(mResizability) ? Y(oldOrientationInverse * relativeGrabOldPosition) : 0,
					Z(mResizability) ? Z(oldOrientationInverse * relativeGrabOldPosition) : 0
				};

				X(strechDir) = X(mResizability) ? abs(X(strechDir)) : 0;
				Y(strechDir) = Y(mResizability) ? abs(Y(strechDir)) : 0;
				Z(strechDir) = Z(mResizability) ? abs(Z(strechDir)) : 0;

				if (mag_sqr(strechDir) != 0)
					normalize(strechDir);

				auto strech = (mag(relativeGrabNewPositionMasked) - mag(relativeGrabOldPositionMasked)) * strechDir;

				mInner->SetSpecifiedSize(mInner->GetSize() + strech);
			}
		}
	}
}

void Boxing::UpdateBoxing()
{
	{
		const auto &innerStyle = mInner->GetEffectiveStyle();
		const auto &layoutStyle = innerStyle.Layout;
		const auto &framingThickness = layoutStyle.Framing.GetThickness();

		mInnerPositionDelta =
			layoutStyle.Padding.GetCenterDelta() +
			framingThickness.GetCenterDelta() +
			layoutStyle.Margin.GetCenterDelta();
		
		mSizeDelta =
			layoutStyle.Padding.GetSizeDelta() +
			framingThickness.GetSizeDelta() +
			layoutStyle.Margin.GetSizeDelta();
	}

	mFrame->SetPose(mInnerPositionDelta);
}

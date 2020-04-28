#define BOOST_BIND_NO_PLACEHOLDERS

#include "Frame.hpp"

#include <cmath>
#include <boost/qvm/vec_access.hpp>
#include "Unicorn/Xr/detail/Theme.hpp"

#include "Corner.hpp"
#include "Edge.hpp"
#include "Face.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;

using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::detail::Framing;

Frame::Frame() :
	Entity("Frame"),
	mCornerX0Y0Z0(AddCornerUnowned({ false, false, false })),
	mCornerX0Y0Z1(AddCornerUnowned({ false, false, true })),
	mCornerX0Y1Z0(AddCornerUnowned({ false, true, false })),
	mCornerX0Y1Z1(AddCornerUnowned({ false, true, true })),
	mCornerX1Y0Z0(AddCornerUnowned({ true, false, false })),
	mCornerX1Y0Z1(AddCornerUnowned({ true, false, true })),
	mCornerX1Y1Z0(AddCornerUnowned({ true, true, false })),
	mCornerX1Y1Z1(AddCornerUnowned({ true, true, true })),
	mEdgeXaY0Z0(AddEdgeUnowned(Axis::X, { false, false })),
	mEdgeXaY0Z1(AddEdgeUnowned(Axis::X, { false, true })),
	mEdgeXaY1Z0(AddEdgeUnowned(Axis::X, { true, false })),
	mEdgeXaY1Z1(AddEdgeUnowned(Axis::X, { true, true })),
	mEdgeYaZ0X0(AddEdgeUnowned(Axis::Y, { false, false })),
	mEdgeYaZ0X1(AddEdgeUnowned(Axis::Y, { false, true })),
	mEdgeYaZ1X0(AddEdgeUnowned(Axis::Y, { true, false })),
	mEdgeYaZ1X1(AddEdgeUnowned(Axis::Y, { true, true })),
	mEdgeZaX0Y0(AddEdgeUnowned(Axis::Z, { false, false })),
	mEdgeZaX0Y1(AddEdgeUnowned(Axis::Z, { false, true })),
	mEdgeZaX1Y0(AddEdgeUnowned(Axis::Z, { true, false })),
	mEdgeZaX1Y1(AddEdgeUnowned(Axis::Z, { true, true })),
	mFaceX0(AddFaceUnowned(Axis::X, false)),
	mFaceX1(AddFaceUnowned(Axis::X, true)),
	mFaceY0(AddFaceUnowned(Axis::Y, false)),
	mFaceY1(AddFaceUnowned(Axis::Y, true)),
	mFaceZ0(AddFaceUnowned(Axis::Z, false)),
	mFaceZ1(AddFaceUnowned(Axis::Z, true)),
	mFenceTouchCount(0)
{
	mCornerX0Y0Z0->SetMode(FramePiece::Mode::Invisible);
	mCornerX0Y0Z1->SetMode(FramePiece::Mode::Invisible);
	mCornerX0Y1Z0->SetMode(FramePiece::Mode::Invisible);
	mCornerX0Y1Z1->SetMode(FramePiece::Mode::Invisible);
	mCornerX1Y0Z0->SetMode(FramePiece::Mode::Invisible);
	mCornerX1Y0Z1->SetMode(FramePiece::Mode::Invisible);
	mCornerX1Y1Z0->SetMode(FramePiece::Mode::Invisible);
	mCornerX1Y1Z1->SetMode(FramePiece::Mode::Invisible);
	
	mEdgeXaY0Z0->SetMode(FramePiece::Mode::Invisible);
	mEdgeXaY0Z1->SetMode(FramePiece::Mode::Invisible);
	mEdgeXaY1Z0->SetMode(FramePiece::Mode::Invisible);
	mEdgeXaY1Z1->SetMode(FramePiece::Mode::Invisible);
	mEdgeYaZ0X0->SetMode(FramePiece::Mode::Invisible);
	mEdgeYaZ0X1->SetMode(FramePiece::Mode::Invisible);
	mEdgeYaZ1X0->SetMode(FramePiece::Mode::Invisible);
	mEdgeYaZ1X1->SetMode(FramePiece::Mode::Invisible);
	mEdgeZaX0Y0->SetMode(FramePiece::Mode::Invisible);
	mEdgeZaX0Y1->SetMode(FramePiece::Mode::Invisible);
	mEdgeZaX1Y0->SetMode(FramePiece::Mode::Invisible);
	mEdgeZaX1Y1->SetMode(FramePiece::Mode::Invisible);
	
	mFaceX0->SetMode(FramePiece::Mode::Invisible);
	mFaceX1->SetMode(FramePiece::Mode::Invisible);
	mFaceY0->SetMode(FramePiece::Mode::Invisible);
	mFaceY1->SetMode(FramePiece::Mode::Invisible);
	mFaceZ0->SetMode(FramePiece::Mode::Solid);
	mFaceZ1->SetMode(FramePiece::Mode::Invisible);
}

void Frame::SetInnerSize(vec<Length, 3> innerSize)
{
	mInnerSize = innerSize;
	UpdateFence();
}

vec<Length, 3> Frame::GetSizeDelta()
{
	// TODO: Update based on Wisp mode.
	
	const auto theme = GetTheme();

	const auto outerThickness =
		max
		(
			{
				theme->GetFrameCornerOuterThickness(),
				theme->GetFrameEdgeOuterThickness(),
				theme->GetFrameFaceOuterThickness()
			}
		);

	return 2 * vec<Length, 3>{ outerThickness, outerThickness, outerThickness };
}

void Frame::SetSpecifiedStyle(const Styling::StyleSpec &style)
{
	mCornerX0Y0Z0->SetSpecifiedStyle(style);
	mCornerX0Y0Z1->SetSpecifiedStyle(style);
	mCornerX0Y1Z0->SetSpecifiedStyle(style);
	mCornerX0Y1Z1->SetSpecifiedStyle(style);
	mCornerX1Y0Z0->SetSpecifiedStyle(style);
	mCornerX1Y0Z1->SetSpecifiedStyle(style);
	mCornerX1Y1Z0->SetSpecifiedStyle(style);
	mCornerX1Y1Z1->SetSpecifiedStyle(style);

	mEdgeXaY0Z0->SetSpecifiedStyle(style);
	mEdgeXaY0Z1->SetSpecifiedStyle(style);
	mEdgeXaY1Z0->SetSpecifiedStyle(style);
	mEdgeXaY1Z1->SetSpecifiedStyle(style);

	mEdgeYaZ0X0->SetSpecifiedStyle(style);
	mEdgeYaZ0X1->SetSpecifiedStyle(style);
	mEdgeYaZ1X0->SetSpecifiedStyle(style);
	mEdgeYaZ1X1->SetSpecifiedStyle(style);

	mEdgeZaX0Y0->SetSpecifiedStyle(style);
	mEdgeZaX0Y1->SetSpecifiedStyle(style);
	mEdgeZaX1Y0->SetSpecifiedStyle(style);
	mEdgeZaX1Y1->SetSpecifiedStyle(style);
	
	mFaceX0->SetSpecifiedStyle(style);
	mFaceX1->SetSpecifiedStyle(style);
	mFaceY0->SetSpecifiedStyle(style);
	mFaceY1->SetSpecifiedStyle(style);
	mFaceZ0->SetSpecifiedStyle(style);
	mFaceZ1->SetSpecifiedStyle(style);
}

void Frame::SetIsHighlighted(bool isHighlighted)
{
	mCornerX0Y0Z0->SetIsHighlighted(isHighlighted);
	mCornerX0Y0Z1->SetIsHighlighted(isHighlighted);
	mCornerX0Y1Z0->SetIsHighlighted(isHighlighted);
	mCornerX0Y1Z1->SetIsHighlighted(isHighlighted);
	mCornerX1Y0Z0->SetIsHighlighted(isHighlighted);
	mCornerX1Y0Z1->SetIsHighlighted(isHighlighted);
	mCornerX1Y1Z0->SetIsHighlighted(isHighlighted);
	mCornerX1Y1Z1->SetIsHighlighted(isHighlighted);

	mEdgeXaY0Z0->SetIsHighlighted(isHighlighted);
	mEdgeXaY0Z1->SetIsHighlighted(isHighlighted);
	mEdgeXaY1Z0->SetIsHighlighted(isHighlighted);
	mEdgeXaY1Z1->SetIsHighlighted(isHighlighted);

	mEdgeYaZ0X0->SetIsHighlighted(isHighlighted);
	mEdgeYaZ0X1->SetIsHighlighted(isHighlighted);
	mEdgeYaZ1X0->SetIsHighlighted(isHighlighted);
	mEdgeYaZ1X1->SetIsHighlighted(isHighlighted);

	mEdgeZaX0Y0->SetIsHighlighted(isHighlighted);
	mEdgeZaX0Y1->SetIsHighlighted(isHighlighted);
	mEdgeZaX1Y0->SetIsHighlighted(isHighlighted);
	mEdgeZaX1Y1->SetIsHighlighted(isHighlighted);
}

optional<vec<bool, 3>> Frame::GetCornerInfo(Entity *corner) const
{
	if (corner == mCornerX0Y0Z0.get())
		return vec<bool, 3>{ 0, 0, 0 };
	else if (corner == mCornerX0Y0Z1.get())
		return vec<bool, 3>{ 0, 0, 1 };
	else if (corner == mCornerX0Y1Z0.get())
		return vec<bool, 3>{ 0, 1, 0 };
	else if (corner == mCornerX0Y1Z1.get())
		return vec<bool, 3>{ 0, 1, 1 };
	else if (corner == mCornerX1Y0Z0.get())
		return vec<bool, 3>{ 1, 0, 0 };
	else if (corner == mCornerX1Y0Z1.get())
		return vec<bool, 3>{ 1, 0, 1 };
	else if (corner == mCornerX1Y1Z0.get())
		return vec<bool, 3>{ 1, 1, 0 };
	else if (corner == mCornerX1Y1Z1.get())
		return vec<bool, 3>{ 1, 1, 1 };

	return nullopt;
}

bool Frame::GetFenceIsBeingTouched()
{
	return mFenceTouchCount;
}

void Frame::HandleThemeChanged()
{
	UpdateFence();
	mSizeDeltaChanged(GetSizeDelta());
}

void Frame::HandlePieceIsTouchedChanged(bool oldPieceIsTouched, bool newPieceIsTouched)
{
	if (!oldPieceIsTouched and newPieceIsTouched)
	{
		if (++mFenceTouchCount == 1)
			mFenceIsTouchedChanged(false, true);
	}
	else if (oldPieceIsTouched and !newPieceIsTouched)
	{
		if (--mFenceTouchCount == 0)
			mFenceIsTouchedChanged(true, false);
	}
}

void Frame::UpdateFence()
{
	auto &&theme = GetTheme();
	const auto innerSize = mInnerSize;
	
	const auto innerWidth = X(innerSize);
	const auto innerHeight = Y(innerSize);
	const auto innerDepth = Z(innerSize);

	const auto cornerX = innerWidth/2;
	const auto cornerY = innerHeight/2;
	const auto cornerZ = innerDepth/2;

	mCornerX0Y0Z0->SetPose(Pose(-cornerX, -cornerY, -cornerZ));
	mCornerX0Y0Z1->SetPose(Pose(-cornerX, -cornerY, cornerZ));
	mCornerX0Y1Z0->SetPose(Pose(-cornerX, cornerY, -cornerZ));
	mCornerX0Y1Z1->SetPose(Pose(-cornerX, cornerY, cornerZ));
	mCornerX1Y0Z0->SetPose(Pose(cornerX, -cornerY, -cornerZ));
	mCornerX1Y0Z1->SetPose(Pose(cornerX, -cornerY, cornerZ));
	mCornerX1Y1Z0->SetPose(Pose(cornerX, cornerY, -cornerZ));
	mCornerX1Y1Z1->SetPose(Pose(cornerX, cornerY, cornerZ));

	const auto edgeX = innerWidth/2;
	const auto edgeY = innerHeight/2;
	const auto edgeZ = innerDepth/2;
	const auto cornerInnerThickness = theme->GetFrameCornerInnerThickness();
	const auto edgeWidth = innerWidth - cornerInnerThickness;
	const auto edgeHeight = innerHeight - cornerInnerThickness;
	const auto edgeDepth = innerDepth - cornerInnerThickness;

	const double tauDiv4 = acos(-1.0)/2;
	auto &&rotx = rotx_quat(tauDiv4);
	auto &&rotxm = rotx_quat(-tauDiv4);
	auto &&roty = roty_quat(tauDiv4);
	auto &&rotym = roty_quat(-tauDiv4);
	auto &&rotz = rotz_quat(tauDiv4);

	mEdgeXaY0Z0->SetPose(Pose(0, -edgeY, -edgeZ));
	mEdgeXaY0Z0->SetLength(edgeWidth);
	mEdgeXaY0Z1->SetPose(Pose(0, -edgeY, edgeZ));
	mEdgeXaY0Z1->SetLength(edgeWidth);
	mEdgeXaY1Z0->SetPose(Pose(0, edgeY, -edgeZ));
	mEdgeXaY1Z0->SetLength(edgeWidth);
	mEdgeXaY1Z1->SetPose(Pose(0, edgeY, edgeZ));
	mEdgeXaY1Z1->SetLength(edgeWidth);

	mEdgeYaZ0X0->SetPose(Pose(-edgeX, 0, -edgeZ, rotz));
	mEdgeYaZ0X0->SetLength(edgeHeight);
	mEdgeYaZ0X1->SetPose(Pose(edgeX, 0, -edgeZ, rotz));
	mEdgeYaZ0X1->SetLength(edgeHeight);
	mEdgeYaZ1X0->SetPose(Pose(-edgeX, 0, edgeZ, rotz));
	mEdgeYaZ1X0->SetLength(edgeHeight);
	mEdgeYaZ1X1->SetPose(Pose(edgeX, 0, edgeZ, rotz));
	mEdgeYaZ1X1->SetLength(edgeHeight);

	mEdgeZaX0Y0->SetPose(Pose(-edgeX, -edgeY, 0, roty));
	mEdgeZaX0Y0->SetLength(edgeDepth);
	mEdgeZaX0Y1->SetPose(Pose(-edgeX, edgeY, 0, roty));
	mEdgeZaX0Y1->SetLength(edgeDepth);
	mEdgeZaX1Y0->SetPose(Pose(edgeX, -edgeY, 0, roty));
	mEdgeZaX1Y0->SetLength(edgeDepth);
	mEdgeZaX1Y1->SetPose(Pose(edgeX, edgeY, 0, roty));
	mEdgeZaX1Y1->SetLength(edgeDepth);

	const auto faceX = innerWidth/2;
	const auto faceY = innerHeight/2;
	const auto faceZ = innerDepth/2;
	const auto edgeInnerThickness = theme->GetFrameEdgeInnerThickness();
	const auto faceWidth = innerWidth - edgeInnerThickness;
	const auto faceHeight = innerHeight - edgeInnerThickness;
	const auto faceDepth = innerDepth - edgeInnerThickness;

	mFaceX0->SetPose(Pose(-faceX, 0, 0, roty));
	mFaceX0->SetWidthAndHeight(faceDepth, faceHeight);
	mFaceX1->SetPose(Pose(faceX, 0, 0, rotym));
	mFaceX1->SetWidthAndHeight(faceDepth, faceHeight);

	mFaceY0->SetPose(Pose(0, -faceY, 0, rotxm));
	mFaceY0->SetWidthAndHeight(faceWidth, faceDepth);
	mFaceY1->SetPose(Pose(0, faceY, 0, rotx));
	mFaceY1->SetWidthAndHeight(faceWidth, faceDepth);

	mFaceZ0->SetPose(Pose(0, 0, -faceZ));
	mFaceZ0->SetWidthAndHeight(faceWidth, faceHeight);
	mFaceZ1->SetPose(Pose(0, 0, faceZ, roty_quat(tauDiv4 * 2.0)));
	mFaceZ1->SetWidthAndHeight(faceWidth, faceHeight);
}

unique_ptr<Corner> Frame::AddCornerUnowned(vec<bool, 3> position)
{
	auto piece = AddChildUnowned(make_unique<Corner>(position));
	piece->AddGrabChangedHandler([this](auto &&g, auto &&b) { mPieceGrabChanged(g, b); });
	piece->AddIsBeingTouchedChangedHandler(bind(&Frame::HandlePieceIsTouchedChanged, this, _1, _2));

	return piece;
}

unique_ptr<Edge> Frame::AddEdgeUnowned(Axis axis, vec<bool, 2> position)
{
	auto piece = AddChildUnowned(make_unique<Edge>(axis, position));
	piece->AddGrabChangedHandler([this](auto &&g, auto &&b) { mPieceGrabChanged(g, b); });
	piece->AddIsBeingTouchedChangedHandler(bind(&Frame::HandlePieceIsTouchedChanged, this, _1, _2));

	return piece;
}

unique_ptr<Face> Frame::AddFaceUnowned(Axis axis, bool position)
{
	auto piece = AddChildUnowned(make_unique<Face>(axis, position));
	piece->AddGrabChangedHandler([this](auto &&g, auto &&b) { mPieceGrabChanged(g, b); });
	piece->AddIsBeingTouchedChangedHandler(bind(&Frame::HandlePieceIsTouchedChanged, this, _1, _2));

	return piece;
}

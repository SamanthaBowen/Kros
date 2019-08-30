#include "Frame.hpp"

#include <cmath>
#include <boost/qvm/vec_access.hpp>
#include "Unicorn/Xr/detail/Theme.hpp"

#include "Corner.hpp"
#include "Edge.hpp"
#include "Face.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::detail::Framing;

Frame::Frame() :
	Widget("Frame"),
	mCornerX0Y0Z0(AddCornerUnowned()),
	mCornerX0Y0Z1(AddCornerUnowned()),
	mCornerX0Y1Z0(AddCornerUnowned()),
	mCornerX0Y1Z1(AddCornerUnowned()),
	mCornerX1Y0Z0(AddCornerUnowned()),
	mCornerX1Y0Z1(AddCornerUnowned()),
	mCornerX1Y1Z0(AddCornerUnowned()),
	mCornerX1Y1Z1(AddCornerUnowned()),
	mEdgeX0b00(AddEdgeUnowned()),
	mEdgeX0b01(AddEdgeUnowned()),
	mEdgeX0b10(AddEdgeUnowned()),
	mEdgeX0b11(AddEdgeUnowned()),
	mEdgeY0b00(AddEdgeUnowned()),
	mEdgeY0b01(AddEdgeUnowned()),
	mEdgeY0b10(AddEdgeUnowned()),
	mEdgeY0b11(AddEdgeUnowned()),
	mEdgeZ0b00(AddEdgeUnowned()),
	mEdgeZ0b01(AddEdgeUnowned()),
	mEdgeZ0b10(AddEdgeUnowned()),
	mEdgeZ0b11(AddEdgeUnowned()),
	mFaceX0(AddFaceUnowned()),
	mFaceX1(AddFaceUnowned()),
	mFaceY0(AddFaceUnowned()),
	mFaceY1(AddFaceUnowned()),
	mFaceZ0(AddFaceUnowned()),
	mFaceZ1(AddFaceUnowned()),
	mFenceTouchCount(0)
{
	mFaceX0->SetMode(FramePiece::Mode::Wisp);
	mFaceX1->SetMode(FramePiece::Mode::Wisp);
	mFaceY0->SetMode(FramePiece::Mode::Wisp);
	mFaceY1->SetMode(FramePiece::Mode::Wisp);
	mFaceZ0->SetMode(FramePiece::Mode::Solid);
	mFaceZ1->SetMode(FramePiece::Mode::Wisp);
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

	mEdgeX0b00->SetIsHighlighted(isHighlighted);
	mEdgeX0b01->SetIsHighlighted(isHighlighted);
	mEdgeX0b10->SetIsHighlighted(isHighlighted);
	mEdgeX0b11->SetIsHighlighted(isHighlighted);

	mEdgeY0b00->SetIsHighlighted(isHighlighted);
	mEdgeY0b01->SetIsHighlighted(isHighlighted);
	mEdgeY0b10->SetIsHighlighted(isHighlighted);
	mEdgeY0b11->SetIsHighlighted(isHighlighted);

	mEdgeZ0b00->SetIsHighlighted(isHighlighted);
	mEdgeZ0b01->SetIsHighlighted(isHighlighted);
	mEdgeZ0b10->SetIsHighlighted(isHighlighted);
	mEdgeZ0b11->SetIsHighlighted(isHighlighted);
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
}

void Frame::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	UpdateFence();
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
	const auto size = GetSize();
	const auto cornerThickness = theme->GetFenceCornerThickness();
	const auto cornerThicknessHalf = cornerThickness/2;

	const auto width = X(size);
	const auto height = Y(size);
	const auto depth = Z(size);

	const auto cornerX = width/2 - cornerThicknessHalf;
	const auto cornerY = height/2 - cornerThicknessHalf;
	const auto cornerZ = depth/2 - cornerThicknessHalf;

	mCornerX0Y0Z0->SetPose(Pose(-cornerX, -cornerY, -cornerZ));
	mCornerX0Y0Z1->SetPose(Pose(-cornerX, -cornerY, cornerZ));
	mCornerX0Y1Z0->SetPose(Pose(-cornerX, cornerY, -cornerZ));
	mCornerX0Y1Z1->SetPose(Pose(-cornerX, cornerY, cornerZ));
	mCornerX1Y0Z0->SetPose(Pose(cornerX, -cornerY, -cornerZ));
	mCornerX1Y0Z1->SetPose(Pose(cornerX, -cornerY, cornerZ));
	mCornerX1Y1Z0->SetPose(Pose(cornerX, cornerY, -cornerZ));
	mCornerX1Y1Z1->SetPose(Pose(cornerX, cornerY, cornerZ));

	const auto edgeThickness = theme->GetFenceEdgeThickness();
	const auto edgeThicknessHalf = edgeThickness/2;

	const auto edgeX = width/2 - edgeThicknessHalf;
	const auto edgeY = height/2 - edgeThicknessHalf;
	const auto edgeZ = depth/2 - edgeThicknessHalf;
	const auto edgeWidth = width - 2*cornerThickness;
	const auto edgeHeight = height - 2*cornerThickness;
	const auto edgeDepth = depth - 2*cornerThickness;

	const double tauDiv4 = acos(-1.0)/2;
	auto &&rotx = rotx_quat(tauDiv4);
	auto &&rotxm = rotx_quat(-tauDiv4);
	auto &&roty = roty_quat(tauDiv4);
	auto &&rotym = roty_quat(-tauDiv4);
	auto &&rotz = rotz_quat(tauDiv4);

	mEdgeX0b00->SetPose(Pose(0, -edgeY, -edgeZ));
	mEdgeX0b00->SetLength(edgeWidth);
	mEdgeX0b01->SetPose(Pose(0, -edgeY, edgeZ));
	mEdgeX0b01->SetLength(edgeWidth);
	mEdgeX0b10->SetPose(Pose(0, edgeY, -edgeZ));
	mEdgeX0b10->SetLength(edgeWidth);
	mEdgeX0b11->SetPose(Pose(0, edgeY, edgeZ));
	mEdgeX0b11->SetLength(edgeWidth);

	mEdgeY0b00->SetPose(Pose(-edgeX, 0, -edgeZ, rotz));
	mEdgeY0b00->SetLength(edgeHeight);
	mEdgeY0b01->SetPose(Pose(-edgeX, 0, edgeZ, rotz));
	mEdgeY0b01->SetLength(edgeHeight);
	mEdgeY0b10->SetPose(Pose(edgeX, 0, -edgeZ, rotz));
	mEdgeY0b10->SetLength(edgeHeight);
	mEdgeY0b11->SetPose(Pose(edgeX, 0, edgeZ, rotz));
	mEdgeY0b11->SetLength(edgeHeight);

	mEdgeZ0b00->SetPose(Pose(-edgeX, -edgeY, 0, roty));
	mEdgeZ0b00->SetLength(edgeDepth);
	mEdgeZ0b01->SetPose(Pose(-edgeX, edgeY, 0, roty));
	mEdgeZ0b01->SetLength(edgeDepth);
	mEdgeZ0b10->SetPose(Pose(edgeX, -edgeY, 0, roty));
	mEdgeZ0b10->SetLength(edgeDepth);
	mEdgeZ0b11->SetPose(Pose(edgeX, edgeY, 0, roty));
	mEdgeZ0b11->SetLength(edgeDepth);

	const auto faceWidth = width - edgeThickness;
	const auto faceHeight = height - edgeThickness;
	const auto faceDepth = depth - edgeThickness;

	mFaceX0->SetPose(Pose(-edgeX, 0, 0, roty));
	mFaceX0->SetWidthAndHeight(faceDepth, faceHeight);
	mFaceX1->SetPose(Pose(edgeX, 0, 0, rotym));
	mFaceX1->SetWidthAndHeight(faceDepth, faceHeight);

	mFaceY0->SetPose(Pose(0, -edgeY, 0, rotxm));
	mFaceY0->SetWidthAndHeight(faceWidth, faceDepth);
	mFaceY1->SetPose(Pose(0, edgeY, 0, rotx));
	mFaceY1->SetWidthAndHeight(faceWidth, faceDepth);

	mFaceZ0->SetPose(Pose(0, 0, -edgeZ));
	mFaceZ0->SetWidthAndHeight(faceWidth, faceHeight);
	mFaceZ1->SetPose(Pose(0, 0, edgeZ, roty_quat(tauDiv4 * 2.0)));
	mFaceZ1->SetWidthAndHeight(faceWidth, faceHeight);
}

unique_ptr<Corner> Frame::AddCornerUnowned()
{
	auto piece = AddChildUnowned(make_unique<Corner>());
	piece->AddGrabChangedHandler([this](auto &&g, auto &&b) { mPieceGrabChanged(g, b); });
	piece->AddIsBeingTouchedChangedHandler(bind(&Frame::HandlePieceIsTouchedChanged, this, _1, _2));

	return piece;
}

unique_ptr<Edge> Frame::AddEdgeUnowned()
{
	auto piece = AddChildUnowned(make_unique<Edge>());
	piece->AddGrabChangedHandler([this](auto &&g, auto &&b) { mPieceGrabChanged(g, b); });
	piece->AddIsBeingTouchedChangedHandler(bind(&Frame::HandlePieceIsTouchedChanged, this, _1, _2));

	return piece;
}

unique_ptr<Face> Frame::AddFaceUnowned()
{
	auto piece = AddChildUnowned(make_unique<Face>());
	piece->AddGrabChangedHandler([this](auto &&g, auto &&b) { mPieceGrabChanged(g, b); });
	piece->AddIsBeingTouchedChangedHandler(bind(&Frame::HandlePieceIsTouchedChanged, this, _1, _2));

	return piece;
}

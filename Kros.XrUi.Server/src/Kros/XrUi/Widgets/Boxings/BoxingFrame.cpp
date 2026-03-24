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

#include "BoxingFrame.hpp"

#include <cmath>
#include <boost/qvm/vec_access.hpp>
#include "Kros/XrUi/detail/Theme.hpp"

#include "detail/Corner.hpp"
#include "detail/Edge.hpp"
#include "detail/Face.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;

using namespace Kros::Utils::Geometry;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::detail;

BoxingFrame::BoxingFrame() :
	StylableEntity("Boxing Frame"),
	/*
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
	*/
	mFaceX0(AddFaceUnowned(Axis::X, false)),
	mFaceX1(AddFaceUnowned(Axis::X, true)),
	mFaceY0(AddFaceUnowned(Axis::Y, false)),
	mFaceY1(AddFaceUnowned(Axis::Y, true)),
	mFaceZ0(AddFaceUnowned(Axis::Z, false)),
	mFaceZ1(AddFaceUnowned(Axis::Z, true)),
	mFenceTouchCount(0)
{
	/*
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
	*/

	const auto pieceStyle =
		StyleBlock
		{
			LayoutStyleSpec { BoxThicknessSpec::Inherit, BoxThicknessSpec::Inherit, FramingSpec::Inherit },
			BoxingStyleSpec::Inherit
		};

	/*
	mCornerX0Y0Z0->SetSpecifiedStyle(pieceStyle);
	mCornerX0Y0Z1->SetSpecifiedStyle(pieceStyle);
	mCornerX0Y1Z0->SetSpecifiedStyle(pieceStyle);
	mCornerX0Y1Z1->SetSpecifiedStyle(pieceStyle);
	mCornerX1Y0Z0->SetSpecifiedStyle(pieceStyle);
	mCornerX1Y0Z1->SetSpecifiedStyle(pieceStyle);
	mCornerX1Y1Z0->SetSpecifiedStyle(pieceStyle);
	mCornerX1Y1Z1->SetSpecifiedStyle(pieceStyle);

	mEdgeXaY0Z0->SetSpecifiedStyle(pieceStyle);
	mEdgeXaY0Z1->SetSpecifiedStyle(pieceStyle);
	mEdgeXaY1Z0->SetSpecifiedStyle(pieceStyle);
	mEdgeXaY1Z1->SetSpecifiedStyle(pieceStyle);

	mEdgeYaZ0X0->SetSpecifiedStyle(pieceStyle);
	mEdgeYaZ0X1->SetSpecifiedStyle(pieceStyle);
	mEdgeYaZ1X0->SetSpecifiedStyle(pieceStyle);
	mEdgeYaZ1X1->SetSpecifiedStyle(pieceStyle);

	mEdgeZaX0Y0->SetSpecifiedStyle(pieceStyle);
	mEdgeZaX0Y1->SetSpecifiedStyle(pieceStyle);
	mEdgeZaX1Y0->SetSpecifiedStyle(pieceStyle);
	mEdgeZaX1Y1->SetSpecifiedStyle(pieceStyle);
	*/
	
	mFaceX0->SetSpecifiedStyle(pieceStyle);
	mFaceX1->SetSpecifiedStyle(pieceStyle);
	mFaceY0->SetSpecifiedStyle(pieceStyle);
	mFaceY1->SetSpecifiedStyle(pieceStyle);
	mFaceZ0->SetSpecifiedStyle(pieceStyle);
	mFaceZ1->SetSpecifiedStyle(pieceStyle);

	mStyleEffectiveChangedConnection =
		AddEffectiveStyleChangedHandler(bind(&BoxingFrame::HandleEffectiveStyleChanged, this, _1, _2));
}

void BoxingFrame::SetInnerSize(vec<Length, 3> innerSize)
{
	mInnerSize = innerSize;
	UpdateFence();
}

optional<Vec3<bool>> BoxingFrame::GetCornerInfo(Entity *corner) const
{
	/*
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
	*/

	return nullopt;
}

bool BoxingFrame::GetFenceIsBeingTouched()
{
	return mFenceTouchCount;
}

void BoxingFrame::HandleEffectiveStyleChanged(const Style &oldEffectiveStyle, const Style &newEffectiveStyle)
{
	const auto& framingFaces = newEffectiveStyle.Layout.Framing.Faces;

	mFaceX0->SetMode(framingFaces.GetVisibility().Left ? FramePiece::Mode::Solid : FramePiece::Mode::Invisible);
	mFaceX1->SetMode(framingFaces.GetVisibility().Right ? FramePiece::Mode::Solid : FramePiece::Mode::Invisible);
	mFaceY0->SetMode(framingFaces.GetVisibility().Bottom ? FramePiece::Mode::Solid : FramePiece::Mode::Invisible);
	mFaceY1->SetMode(framingFaces.GetVisibility().Top ? FramePiece::Mode::Solid : FramePiece::Mode::Invisible);
	mFaceZ0->SetMode(framingFaces.GetVisibility().Back ? FramePiece::Mode::Solid : FramePiece::Mode::Invisible);
	mFaceZ1->SetMode(framingFaces.GetVisibility().Front ? FramePiece::Mode::Solid : FramePiece::Mode::Invisible);

	UpdateFence();
}

void BoxingFrame::HandleThemeChanged()
{
	UpdateFence();
}

void BoxingFrame::HandlePieceIsTouchedChanged(bool oldPieceIsTouched, bool newPieceIsTouched)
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

void BoxingFrame::UpdateFence()
{
	auto &&theme = GetTheme();
	const auto innerSizeHalf = mInnerSize / 2;

	/*
	mCornerX0Y0Z0->SetPose(Pose(-cornerX, -cornerY, -cornerZ));
	mCornerX0Y0Z1->SetPose(Pose(-cornerX, -cornerY, cornerZ));
	mCornerX0Y1Z0->SetPose(Pose(-cornerX, cornerY, -cornerZ));
	mCornerX0Y1Z1->SetPose(Pose(-cornerX, cornerY, cornerZ));
	mCornerX1Y0Z0->SetPose(Pose(cornerX, -cornerY, -cornerZ));
	mCornerX1Y0Z1->SetPose(Pose(cornerX, -cornerY, cornerZ));
	mCornerX1Y1Z0->SetPose(Pose(cornerX, cornerY, -cornerZ));
	mCornerX1Y1Z1->SetPose(Pose(cornerX, cornerY, cornerZ));
	*/

	const double tauDiv4 = acos(-1.0)/2;
	auto &&rotx = rotx_quat(tauDiv4);
	auto &&rotxm = rotx_quat(-tauDiv4);
	auto &&roty = roty_quat(tauDiv4);
	auto &&rotym = roty_quat(-tauDiv4);
	auto &&rotz = rotz_quat(tauDiv4);

	/*
	const auto cornerInnerThickness = theme->GetFrameCornerInnerThickness();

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
	*/

	const auto layoutStyle = GetEffectiveStyle().Layout;
	const auto padding = layoutStyle.Padding;
	const auto framingThickness = layoutStyle.Framing.GetThickness();
	const auto paddingFraming = padding + framingThickness;
	const auto offset = -paddingFraming.GetCenterDelta();

	const vec<Length, 3> frameSize =
		{
			X(mInnerSize) + paddingFraming.Left + paddingFraming.Right,
			Y(mInnerSize) + paddingFraming.Bottom + paddingFraming.Top,
			Z(mInnerSize) + paddingFraming.Back + paddingFraming.Front
		};

	mFaceX0->SetPose(Pose(-X(innerSizeHalf) - padding.Left, Y(offset), Z(offset), roty));
	mFaceX1->SetPose(Pose(X(innerSizeHalf) + padding.Right, Y(offset), Z(offset), rotym));
	mFaceX0->SetWidthAndHeight(Z(frameSize), Y(frameSize));
	mFaceX1->SetWidthAndHeight(Z(frameSize), Y(frameSize));

	mFaceY0->SetPose(Pose(X(offset), -Y(innerSizeHalf) - padding.Bottom, Z(offset), rotxm));
	mFaceY1->SetPose(Pose(X(offset), Y(innerSizeHalf) + padding.Top, Z(offset), rotx));
	mFaceY0->SetWidthAndHeight(X(frameSize), Z(frameSize));
	mFaceY1->SetWidthAndHeight(X(frameSize), Z(frameSize));

	mFaceZ0->SetPose(Pose(X(offset), Y(offset), -Z(innerSizeHalf) - padding.Back));
	mFaceZ1->SetPose(Pose(X(offset), Y(offset), Z(innerSizeHalf) + padding.Front, roty_quat(tauDiv4 * 2.0)));
	mFaceZ0->SetWidthAndHeight(X(frameSize), Y(frameSize));
	mFaceZ1->SetWidthAndHeight(X(frameSize), Y(frameSize));
}

unique_ptr<Corner> BoxingFrame::AddCornerUnowned(vec<bool, 3> position)
{
	auto piece = AddChildUnowned(make_unique<Corner>(position));
	piece->AddGrabChangedHandler([this](auto &&g, auto &&b) { mPieceGrabChanged(g, b); });
	piece->AddIsBeingTouchedChangedHandler(bind(&BoxingFrame::HandlePieceIsTouchedChanged, this, _1, _2));

	return piece;
}

unique_ptr<Edge> BoxingFrame::AddEdgeUnowned(Axis axis, vec<bool, 2> position)
{
	auto piece = AddChildUnowned(make_unique<Edge>(axis, position));
	piece->AddGrabChangedHandler([this](auto &&g, auto &&b) { mPieceGrabChanged(g, b); });
	piece->AddIsBeingTouchedChangedHandler(bind(&BoxingFrame::HandlePieceIsTouchedChanged, this, _1, _2));

	return piece;
}

unique_ptr<Face> BoxingFrame::AddFaceUnowned(Axis axis, bool position)
{
	auto piece = AddChildUnowned(make_unique<Face>(axis, position));
	piece->AddGrabChangedHandler([this](auto &&g, auto &&b) { mPieceGrabChanged(g, b); });
	piece->AddIsBeingTouchedChangedHandler(bind(&BoxingFrame::HandlePieceIsTouchedChanged, this, _1, _2));

	return piece;
}

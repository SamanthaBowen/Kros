#include "Unicorn/Xr/Widgets/Fencing/CubeFence.hpp"

#include <cmath>
#include <boost/qvm/vec_access.hpp>
#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Fencing;

template <typename P, typename S>
inline void AddGrabChangedHandler(P &&piece, S &&signal)
{
	piece->AddGrabChangedHandler([&signal](auto &&g, auto &&b) { signal(g, b); });
}

CubeFence::CubeFence() :
	Fence("Cube Fence"),
	mCornerX0Y0Z0(AddChildUnowned(make_unique<Corner>())),
	mCornerX0Y0Z1(AddChildUnowned(make_unique<Corner>())),
	mCornerX0Y1Z0(AddChildUnowned(make_unique<Corner>())),
	mCornerX0Y1Z1(AddChildUnowned(make_unique<Corner>())),
	mCornerX1Y0Z0(AddChildUnowned(make_unique<Corner>())),
	mCornerX1Y0Z1(AddChildUnowned(make_unique<Corner>())),
	mCornerX1Y1Z0(AddChildUnowned(make_unique<Corner>())),
	mCornerX1Y1Z1(AddChildUnowned(make_unique<Corner>())),
	mEdgeX0b00(AddChildUnowned(make_unique<Edge>())),
	mEdgeX0b01(AddChildUnowned(make_unique<Edge>())),
	mEdgeX0b10(AddChildUnowned(make_unique<Edge>())),
	mEdgeX0b11(AddChildUnowned(make_unique<Edge>())),
	mEdgeY0b00(AddChildUnowned(make_unique<Edge>())),
	mEdgeY0b01(AddChildUnowned(make_unique<Edge>())),
	mEdgeY0b10(AddChildUnowned(make_unique<Edge>())),
	mEdgeY0b11(AddChildUnowned(make_unique<Edge>())),
	mEdgeZ0b00(AddChildUnowned(make_unique<Edge>())),
	mEdgeZ0b01(AddChildUnowned(make_unique<Edge>())),
	mEdgeZ0b10(AddChildUnowned(make_unique<Edge>())),
	mEdgeZ0b11(AddChildUnowned(make_unique<Edge>())),
	mFaceX0(AddChildUnowned(make_unique<Face>())),
	mFaceX1(AddChildUnowned(make_unique<Face>())),
	mFaceY0(AddChildUnowned(make_unique<Face>())),
	mFaceY1(AddChildUnowned(make_unique<Face>())),
	mFaceZ0(AddChildUnowned(make_unique<Face>())),
	mFaceZ1(AddChildUnowned(make_unique<Face>()))
{
	AddGrabChangedHandler(mCornerX0Y0Z0, mPieceGrabChanged);
	AddGrabChangedHandler(mCornerX0Y0Z1, mPieceGrabChanged);
	AddGrabChangedHandler(mCornerX0Y1Z0, mPieceGrabChanged);
	AddGrabChangedHandler(mCornerX0Y1Z1, mPieceGrabChanged);
	AddGrabChangedHandler(mCornerX1Y0Z0, mPieceGrabChanged);
	AddGrabChangedHandler(mCornerX1Y0Z1, mPieceGrabChanged);
	AddGrabChangedHandler(mCornerX1Y1Z0, mPieceGrabChanged);
	AddGrabChangedHandler(mCornerX1Y1Z1, mPieceGrabChanged);

	AddGrabChangedHandler(mEdgeX0b00, mPieceGrabChanged);
	AddGrabChangedHandler(mEdgeX0b01, mPieceGrabChanged);
	AddGrabChangedHandler(mEdgeX0b10, mPieceGrabChanged);
	AddGrabChangedHandler(mEdgeX0b11, mPieceGrabChanged);

	AddGrabChangedHandler(mEdgeY0b00, mPieceGrabChanged);
	AddGrabChangedHandler(mEdgeY0b01, mPieceGrabChanged);
	AddGrabChangedHandler(mEdgeY0b10, mPieceGrabChanged);
	AddGrabChangedHandler(mEdgeY0b11, mPieceGrabChanged);

	AddGrabChangedHandler(mEdgeZ0b00, mPieceGrabChanged);
	AddGrabChangedHandler(mEdgeZ0b01, mPieceGrabChanged);
	AddGrabChangedHandler(mEdgeZ0b10, mPieceGrabChanged);
	AddGrabChangedHandler(mEdgeZ0b11, mPieceGrabChanged);

	// TODO: Faces
}

void CubeFence::SetHighlighted(bool highlighted)
{
	mCornerX0Y0Z0->SetHighlighted(highlighted);
	mCornerX0Y0Z1->SetHighlighted(highlighted);
	mCornerX0Y1Z0->SetHighlighted(highlighted);
	mCornerX0Y1Z1->SetHighlighted(highlighted);
	mCornerX1Y0Z0->SetHighlighted(highlighted);
	mCornerX1Y0Z1->SetHighlighted(highlighted);
	mCornerX1Y1Z0->SetHighlighted(highlighted);
	mCornerX1Y1Z1->SetHighlighted(highlighted);

	mEdgeX0b00->SetHighlighted(highlighted);
	mEdgeX0b01->SetHighlighted(highlighted);
	mEdgeX0b10->SetHighlighted(highlighted);
	mEdgeX0b11->SetHighlighted(highlighted);

	mEdgeY0b00->SetHighlighted(highlighted);
	mEdgeY0b01->SetHighlighted(highlighted);
	mEdgeY0b10->SetHighlighted(highlighted);
	mEdgeY0b11->SetHighlighted(highlighted);

	mEdgeZ0b00->SetHighlighted(highlighted);
	mEdgeZ0b01->SetHighlighted(highlighted);
	mEdgeZ0b10->SetHighlighted(highlighted);
	mEdgeZ0b11->SetHighlighted(highlighted);
}

optional<vec<bool, 3>> CubeFence::GetCornerInfo(Entity *corner) const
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

void CubeFence::HandleThemeChanged()
{
	UpdateFence();
}

void CubeFence::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	UpdateFence();
}

void CubeFence::UpdateFence()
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

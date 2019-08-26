#include "Unicorn/Xr/Widgets/Fencing/CubeFence.hpp"

#include <cmath>
#include <boost/qvm/vec_access.hpp>
#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Fencing;

CubeFence::CubeFence() :
	Fence("Cube Fence"),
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
	mFaceZ1(AddFaceUnowned())
{
}

void CubeFence::SetIsHighlighted(bool isHighlighted)
{
	mCornerX0Y0Z0->SetHighlighted(isHighlighted);
	mCornerX0Y0Z1->SetHighlighted(isHighlighted);
	mCornerX0Y1Z0->SetHighlighted(isHighlighted);
	mCornerX0Y1Z1->SetHighlighted(isHighlighted);
	mCornerX1Y0Z0->SetHighlighted(isHighlighted);
	mCornerX1Y0Z1->SetHighlighted(isHighlighted);
	mCornerX1Y1Z0->SetHighlighted(isHighlighted);
	mCornerX1Y1Z1->SetHighlighted(isHighlighted);

	mEdgeX0b00->SetHighlighted(isHighlighted);
	mEdgeX0b01->SetHighlighted(isHighlighted);
	mEdgeX0b10->SetHighlighted(isHighlighted);
	mEdgeX0b11->SetHighlighted(isHighlighted);

	mEdgeY0b00->SetHighlighted(isHighlighted);
	mEdgeY0b01->SetHighlighted(isHighlighted);
	mEdgeY0b10->SetHighlighted(isHighlighted);
	mEdgeY0b11->SetHighlighted(isHighlighted);

	mEdgeZ0b00->SetHighlighted(isHighlighted);
	mEdgeZ0b01->SetHighlighted(isHighlighted);
	mEdgeZ0b10->SetHighlighted(isHighlighted);
	mEdgeZ0b11->SetHighlighted(isHighlighted);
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

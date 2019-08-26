#include "Unicorn/Xr/Widgets/Fencing/SquareFence.hpp"

#include <cmath>
#include <boost/qvm/vec_access.hpp>
#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Fencing;

SquareFence::SquareFence() :
	Fence("Square Fence"),
	mCornerX0Y0(AddCornerUnowned()),
	mCornerX0Y1(AddCornerUnowned()),
	mCornerX1Y0(AddCornerUnowned()),
	mCornerX1Y1(AddCornerUnowned()),
	mEdgeX0(AddEdgeUnowned()),
	mEdgeX1(AddEdgeUnowned()),
	mEdgeY0(AddEdgeUnowned()),
	mEdgeY1(AddEdgeUnowned()),
	mFaceFront(AddFaceUnowned()),
	mFaceBack(AddFaceUnowned())
{
}

void SquareFence::SetIsHighlighted(bool isHighlighted)
{
	mCornerX0Y0->SetHighlighted(isHighlighted);
	mCornerX0Y1->SetHighlighted(isHighlighted);
	mCornerX1Y0->SetHighlighted(isHighlighted);
	mCornerX1Y1->SetHighlighted(isHighlighted);

	mEdgeX0->SetHighlighted(isHighlighted);
	mEdgeX1->SetHighlighted(isHighlighted);
	mEdgeY0->SetHighlighted(isHighlighted);
	mEdgeY1->SetHighlighted(isHighlighted);
}

optional<vec<bool, 3>> SquareFence::GetCornerInfo(Entity *corner) const
{
	if (corner == mCornerX0Y0.get())
		return vec<bool, 3>{ 0, 0, 0 };
	else if (corner == mCornerX0Y1.get())
		return vec<bool, 3>{ 0, 1, 0 };
	else if (corner == mCornerX1Y0.get())
		return vec<bool, 3>{ 1, 0, 0 };
	else if (corner == mCornerX1Y1.get())
		return vec<bool, 3>{ 1, 1, 0 };

	return nullopt;
}

void SquareFence::HandleThemeChanged()
{
	UpdateFence();
}

void SquareFence::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	UpdateFence();
}

void SquareFence::UpdateFence()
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

	mCornerX0Y0->SetPose(Pose(-cornerX, -cornerY, -cornerZ));
	mCornerX0Y1->SetPose(Pose(-cornerX, cornerY, -cornerZ));
	mCornerX1Y0->SetPose(Pose(cornerX, -cornerY, -cornerZ));
	mCornerX1Y1->SetPose(Pose(cornerX, cornerY, -cornerZ));

	const double tauDiv4 = acos(-1.0)/2;
	auto &&rotz = rotz_quat(tauDiv4);

	const auto edgeThickness = theme->GetFenceEdgeThickness();
	const auto edgeThicknessHalf = edgeThickness/2;

	const auto edgeX = width/2 - edgeThicknessHalf;
	const auto edgeY = height/2 - edgeThicknessHalf;
	const auto edgeZ = depth/2 - edgeThicknessHalf;
	const auto edgeWidth = width - 2*cornerThickness;
	const auto edgeHeight = height - 2*cornerThickness;

	mEdgeX0->SetPose(Pose(0, -edgeY, -edgeZ));
	mEdgeX0->SetLength(edgeWidth);
	mEdgeX1->SetPose(Pose(0, edgeY, -edgeZ));
	mEdgeX1->SetLength(edgeWidth);

	mEdgeY0->SetPose(Pose(-edgeX, 0, -edgeZ, rotz));
	mEdgeY0->SetLength(edgeHeight);
	mEdgeY1->SetPose(Pose(edgeX, 0, -edgeZ, rotz));
	mEdgeY1->SetLength(edgeHeight);

	const auto faceWidth = width - edgeThickness;
	const auto faceHeight = height - edgeThickness;

	mFaceFront->SetPose(Pose(0, 0, -edgeZ));
	mFaceFront->SetWidthAndHeight(faceWidth, faceHeight);

	mFaceBack->SetPose(Pose(0, 0, -edgeZ, roty_quat(tauDiv4 * 2.0)));
	mFaceBack->SetWidthAndHeight(faceWidth, faceHeight);
}

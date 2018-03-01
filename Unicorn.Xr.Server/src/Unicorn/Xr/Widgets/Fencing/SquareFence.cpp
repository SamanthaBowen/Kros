#include "Unicorn/Xr/Widgets/Fencing/SquareFence.hpp"

#include <cmath>
#include <boost/qvm/vec_access.hpp>
#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Fencing;

template <typename P, typename S>
inline void AddGrabChangedHandler(P &&piece, S &&signal)
{
	piece->AddGrabChangedHandler([&signal](auto &&g, auto &&b) { signal(g, b); });
}

SquareFence::SquareFence() :
	Fence("Square Fence"),
	mCornerX0Y0(AddChild(yield_shared(new Corner()))),
	mCornerX0Y1(AddChild(yield_shared(new Corner()))),
	mCornerX1Y0(AddChild(yield_shared(new Corner()))),
	mCornerX1Y1(AddChild(yield_shared(new Corner()))),
	mEdgeX0(AddChild(yield_shared(new Edge()))),
	mEdgeX1(AddChild(yield_shared(new Edge()))),
	mEdgeY0(AddChild(yield_shared(new Edge()))),
	mEdgeY1(AddChild(yield_shared(new Edge()))),
	mFaceFront(AddChild(yield_shared(new Face()))),
	mFaceBack(AddChild(yield_shared(new Face())))
{
	AddGrabChangedHandler(mCornerX0Y0, mPieceGrabChanged);
	AddGrabChangedHandler(mCornerX0Y1, mPieceGrabChanged);
	AddGrabChangedHandler(mCornerX1Y0, mPieceGrabChanged);
	AddGrabChangedHandler(mCornerX1Y1, mPieceGrabChanged);

	AddGrabChangedHandler(mEdgeX0, mPieceGrabChanged);
	AddGrabChangedHandler(mEdgeX1, mPieceGrabChanged);
	AddGrabChangedHandler(mEdgeY0, mPieceGrabChanged);
	AddGrabChangedHandler(mEdgeY1, mPieceGrabChanged);

	// TODO: Faces
}

void SquareFence::SetHighlighted(bool highlighted)
{
	mCornerX0Y0->SetHighlighted(highlighted);
	mCornerX0Y1->SetHighlighted(highlighted);
	mCornerX1Y0->SetHighlighted(highlighted);
	mCornerX1Y1->SetHighlighted(highlighted);

	mEdgeX0->SetHighlighted(highlighted);
	mEdgeX1->SetHighlighted(highlighted);
	mEdgeY0->SetHighlighted(highlighted);
	mEdgeY1->SetHighlighted(highlighted);
}

boost::optional<vec<bool, 3>> SquareFence::GetCornerInfo(const shared_ptr<Entity> &corner) const
{
	if (corner == mCornerX0Y0)
		return {{{0, 0, 0}}};
	else if (corner == mCornerX0Y1)
		return {{{0, 1, 0}}};
	else if (corner == mCornerX1Y0)
		return {{{1, 0, 0}}};
	else if (corner == mCornerX1Y1)
		return {{{1, 1, 0}}};

	return boost::none;
}

void SquareFence::HandleThemeChanged()
{
	UpdateFence();
}

void SquareFence::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	UpdateFence();
}

void SquareFence::UpdateFence()
{
	auto &&theme = GetTheme();
	const auto size = GetSize();
	const auto cornerThickness = theme->GetFenceCornerThickness();
	const auto cornerThicknessHalf = cornerThickness/2;

	const double width = X(size);
	const double height = Y(size);
	const double depth = Z(size);

	const double cornerX = width/2 - cornerThicknessHalf;
	const double cornerY = height/2 - cornerThicknessHalf;
	const double cornerZ = depth/2 - cornerThicknessHalf;

	mCornerX0Y0->SetPose(Pose(-cornerX, -cornerY, -cornerZ));
	mCornerX0Y1->SetPose(Pose(-cornerX, cornerY, -cornerZ));
	mCornerX1Y0->SetPose(Pose(cornerX, -cornerY, -cornerZ));
	mCornerX1Y1->SetPose(Pose(cornerX, cornerY, -cornerZ));

	const double tauDiv4 = acos(-1.0)/2;
	auto &&rotz = rotz_quat(tauDiv4);

	const auto edgeThickness = theme->GetFenceEdgeThickness();
	const auto edgeThicknessHalf = edgeThickness/2;

	const double edgeX = width/2 - edgeThicknessHalf;
	const double edgeY = height/2 - edgeThicknessHalf;
	const double edgeZ = depth/2 - edgeThicknessHalf;
	const double edgeWidth = width - 2*cornerThickness;
	const double edgeHeight = height - 2*cornerThickness;

	mEdgeX0->SetPose(Pose(0, -edgeY, -edgeZ));
	mEdgeX0->SetLength(edgeWidth);
	mEdgeX1->SetPose(Pose(0, edgeY, -edgeZ));
	mEdgeX1->SetLength(edgeWidth);

	mEdgeY0->SetPose(Pose(-edgeX, 0, -edgeZ, rotz));
	mEdgeY0->SetLength(edgeHeight);
	mEdgeY1->SetPose(Pose(edgeX, 0, -edgeZ, rotz));
	mEdgeY1->SetLength(edgeHeight);

	const double faceWidth = width - edgeThickness;
	const double faceHeight = height - edgeThickness;

	mFaceFront->SetPose(Pose(0, 0, -edgeZ));
	mFaceFront->SetWidthAndHeight({{faceWidth, faceHeight}});

	mFaceBack->SetPose(Pose(0, 0, -edgeZ, roty_quat(tauDiv4 * 2.0)));
	mFaceBack->SetWidthAndHeight({{faceWidth, faceHeight}});
}

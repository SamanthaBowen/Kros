#include "Unicorn/Xr/Widgets/Fencing/SquareFence.hpp"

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

SquareFence::SquareFence() :
	Fence("Square Fence"),
	mCornerX0Y0(AddChildUnowned(make_unique<Corner>())),
	mCornerX0Y1(AddChildUnowned(make_unique<Corner>())),
	mCornerX1Y0(AddChildUnowned(make_unique<Corner>())),
	mCornerX1Y1(AddChildUnowned(make_unique<Corner>())),
	mEdgeX0(AddChildUnowned(make_unique<Edge>())),
	mEdgeX1(AddChildUnowned(make_unique<Edge>())),
	mEdgeY0(AddChildUnowned(make_unique<Edge>())),
	mEdgeY1(AddChildUnowned(make_unique<Edge>())),
	mFaceFront(AddChildUnowned(make_unique<Face>())),
	mFaceBack(AddChildUnowned(make_unique<Face>()))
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

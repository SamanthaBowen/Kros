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

void SquareFence::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	auto &&theme = GetTheme();
	const auto cornerThickness = theme->GetFenceCornerThickness();
	const auto &arrangementSize = newSize - cornerThickness * vec<double, 3>{{1, 1, 1}};

	double width = X(arrangementSize);
	double height = Y(arrangementSize);
	double depth = Z(arrangementSize);

	double x = width/2;
	double y = height/2;
	double z = depth/2;

	mCornerX0Y0->SetPose(Pose(-x, -y, -z));
	mCornerX0Y1->SetPose(Pose(-x, y, -z));
	mCornerX1Y0->SetPose(Pose(x, -y, -z));
	mCornerX1Y1->SetPose(Pose(x, y, -z));

	const double tauDiv4 = acos(-1.0)/2;
	auto &&rotz = rotz_quat(tauDiv4);

	width -= cornerThickness;
	height -= cornerThickness;
	depth -= cornerThickness;

	mEdgeX0->SetPose(Pose(0, -y, -z));
	mEdgeX0->SetLength(width);
	mEdgeX1->SetPose(Pose(0, y, -z));
	mEdgeX1->SetLength(width);

	mEdgeY0->SetPose(Pose(-x, 0, -z, rotz));
	mEdgeY0->SetLength(height);
	mEdgeY1->SetPose(Pose(x, 0, -z, rotz));
	mEdgeY1->SetLength(height);

	mFaceFront->SetPose(Pose(0, 0, -z));
	mFaceFront->SetWidthAndHeight({{width, height}});

	mFaceBack->SetPose(Pose(0, 0, -z, roty_quat(tauDiv4 * 2.0)));
	mFaceBack->SetWidthAndHeight({{width, height}});
}

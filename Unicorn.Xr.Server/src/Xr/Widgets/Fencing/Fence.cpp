#include "Fence.hpp"

#include <cmath>
#include <boost/qvm/vec_access.hpp>

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Fencing;

template <typename P, typename S>
inline void AddGrabChangedHandler(P &&piece, S &&signal)
{
	piece->AddGrabChangedHandler([&signal](auto &&g, auto &&b) { signal(g, b); });
}

Fence::Fence() :
	Widget("Fence"),
	mCornerX0Y0Z0(AddChild(yield_shared(new Corner()))),
	mCornerX0Y0Z1(AddChild(yield_shared(new Corner()))),
	mCornerX0Y1Z0(AddChild(yield_shared(new Corner()))),
	mCornerX0Y1Z1(AddChild(yield_shared(new Corner()))),
	mCornerX1Y0Z0(AddChild(yield_shared(new Corner()))),
	mCornerX1Y0Z1(AddChild(yield_shared(new Corner()))),
	mCornerX1Y1Z0(AddChild(yield_shared(new Corner()))),
	mCornerX1Y1Z1(AddChild(yield_shared(new Corner()))),
	mEdgeX0b00(AddChild(yield_shared(new Edge()))),
	mEdgeX0b01(AddChild(yield_shared(new Edge()))),
	mEdgeX0b10(AddChild(yield_shared(new Edge()))),
	mEdgeX0b11(AddChild(yield_shared(new Edge()))),
	mEdgeY0b00(AddChild(yield_shared(new Edge()))),
	mEdgeY0b01(AddChild(yield_shared(new Edge()))),
	mEdgeY0b10(AddChild(yield_shared(new Edge()))),
	mEdgeY0b11(AddChild(yield_shared(new Edge()))),
	mEdgeZ0b00(AddChild(yield_shared(new Edge()))),
	mEdgeZ0b01(AddChild(yield_shared(new Edge()))),
	mEdgeZ0b10(AddChild(yield_shared(new Edge()))),
	mEdgeZ0b11(AddChild(yield_shared(new Edge()))),
	mFaceX0(AddChild(yield_shared(new Face()))),
	mFaceX1(AddChild(yield_shared(new Face()))),
	mFaceY0(AddChild(yield_shared(new Face()))),
	mFaceY1(AddChild(yield_shared(new Face()))),
	mFaceZ0(AddChild(yield_shared(new Face()))),
	mFaceZ1(AddChild(yield_shared(new Face())))
{
	AddGrabChangedHandler(mCornerX0Y0Z0, mPieceGrabChangedHandler);
	AddGrabChangedHandler(mCornerX0Y0Z1, mPieceGrabChangedHandler);
	AddGrabChangedHandler(mCornerX0Y1Z0, mPieceGrabChangedHandler);
	AddGrabChangedHandler(mCornerX0Y1Z1, mPieceGrabChangedHandler);
	AddGrabChangedHandler(mCornerX1Y0Z0, mPieceGrabChangedHandler);
	AddGrabChangedHandler(mCornerX1Y0Z1, mPieceGrabChangedHandler);
	AddGrabChangedHandler(mCornerX1Y1Z0, mPieceGrabChangedHandler);
	AddGrabChangedHandler(mCornerX1Y1Z1, mPieceGrabChangedHandler);

	AddSizeChangedHandler([this](auto &&, auto &&newSize) { HandleSizeChanged(newSize); });
}

void Fence::SetHighlighted(bool highlighted)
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

boost::optional<vec<bool, 3>> Fence::GetCornerInfo(const shared_ptr<Entity> &corner) const
{
	if (corner == mCornerX0Y0Z0)
		return {{{0, 0, 0}}};
	else if (corner == mCornerX0Y0Z1)
		return {{{0, 0, 1}}};
	else if (corner == mCornerX0Y1Z0)
		return {{{0, 1, 0}}};
	else if (corner == mCornerX0Y1Z1)
		return {{{0, 1, 1}}};
	else if (corner == mCornerX1Y0Z0)
		return {{{1, 0, 0}}};
	else if (corner == mCornerX1Y0Z1)
		return {{{1, 0, 1}}};
	else if (corner == mCornerX1Y1Z0)
		return {{{1, 1, 0}}};
	else if (corner == mCornerX1Y1Z1)
		return {{{1, 1, 1}}};

	return boost::none;
}

void Fence::HandleSizeChanged(const vec<double, 3> &newSize)
{
	const auto &arrangementSize = newSize - GetTheme()->GetFenceCornerThickness() * vec<double, 3>{{1, 1, 1}};

	double width = X(arrangementSize);
	double height = Y(arrangementSize);
	double depth = Z(arrangementSize);

	double x = width/2;
	double y = height/2;
	double z = depth/2;

	mCornerX0Y0Z0->SetPose(Pose(-x, -y, -z));
	mCornerX0Y0Z1->SetPose(Pose(-x, -y, z));
	mCornerX0Y1Z0->SetPose(Pose(-x, y, -z));
	mCornerX0Y1Z1->SetPose(Pose(-x, y, z));
	mCornerX1Y0Z0->SetPose(Pose(x, -y, -z));
	mCornerX1Y0Z1->SetPose(Pose(x, -y, z));
	mCornerX1Y1Z0->SetPose(Pose(x, y, -z));
	mCornerX1Y1Z1->SetPose(Pose(x, y, z));

	const double tauDiv4 = acos(-1.0)/2;
	auto &&rotx = rotx_quat(tauDiv4);
	auto &&rotxm = rotx_quat(-tauDiv4);
	auto &&roty = roty_quat(tauDiv4);
	auto &&rotym = roty_quat(-tauDiv4);
	auto &&rotz = rotz_quat(tauDiv4);

	mEdgeX0b00->SetPose(Pose(0, -y, -z));
	mEdgeX0b00->SetLength(width);
	mEdgeX0b01->SetPose(Pose(0, -y, z));
	mEdgeX0b01->SetLength(width);
	mEdgeX0b10->SetPose(Pose(0, y, -z));
	mEdgeX0b10->SetLength(width);
	mEdgeX0b11->SetPose(Pose(0, y, z));
	mEdgeX0b11->SetLength(width);

	mEdgeY0b00->SetPose(Pose(-x, 0, -z, rotz));
	mEdgeY0b00->SetLength(height);
	mEdgeY0b01->SetPose(Pose(-x, 0, z, rotz));
	mEdgeY0b01->SetLength(height);
	mEdgeY0b10->SetPose(Pose(x, 0, -z, rotz));
	mEdgeY0b10->SetLength(height);
	mEdgeY0b11->SetPose(Pose(x, 0, z, rotz));
	mEdgeY0b11->SetLength(height);

	mEdgeZ0b00->SetPose(Pose(-x, -y, 0, roty));
	mEdgeZ0b00->SetLength(depth);
	mEdgeZ0b01->SetPose(Pose(-x, y, 0, roty));
	mEdgeZ0b01->SetLength(depth);
	mEdgeZ0b10->SetPose(Pose(x, -y, 0, roty));
	mEdgeZ0b10->SetLength(depth);
	mEdgeZ0b11->SetPose(Pose(x, y, 0, roty));
	mEdgeZ0b11->SetLength(depth);

	mFaceX0->SetPose(Pose(-x, 0, 0, rotym));
	mFaceX0->SetWidthAndHeight({{depth, height}});
	mFaceX1->SetPose(Pose(x, 0, 0, roty));
	mFaceX1->SetWidthAndHeight({{depth, height}});

	mFaceY0->SetPose(Pose(0, -y, 0, rotx));
	mFaceY0->SetWidthAndHeight({{width, depth}});
	mFaceY1->SetPose(Pose(0, y, 0, rotxm));
	mFaceY1->SetWidthAndHeight({{width, depth}});

	mFaceZ0->SetPose(Pose(0, 0, -z, roty_quat(tauDiv4 * 2.0)));
	mFaceZ0->SetWidthAndHeight({{width, height}});
	mFaceZ1->SetPose(Pose(0, 0, z));
	mFaceZ1->SetWidthAndHeight({{width, height}});
}

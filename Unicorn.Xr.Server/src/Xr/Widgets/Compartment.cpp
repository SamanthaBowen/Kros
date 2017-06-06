#include "Compartment.hpp"

#include <cmath>
#include <boost/qvm/vec_access.hpp>


using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Fencing;

static const double cInnerMargin = 0.02;
static const double cInnerMargin2 = 2 * cInnerMargin;

Compartment::Compartment(shared_ptr<Widget> inner) :
	Widget("Compartment"),
	mInner(AddChild(inner)),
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
	auto &&innerSize = mInner->GetSize();
	double width = X(innerSize);
	double height = Y(innerSize);
	double depth = Z(innerSize);

	AddSizeChangedHandler([this](auto &&, auto &&newSize) { HandleSizeChanged(newSize); });
	SetSize({{width + cInnerMargin2, height + cInnerMargin2, depth + cInnerMargin2}});
}

shared_ptr<Widget> Compartment::GetInnerWidget() const
{
	return mInner;
}

bool Compartment::GetFenceVisible() const
{
	return mFenceVisible;
}

void Compartment::SetFenceVisible(bool fenceVisible)
{
	mFenceVisible = fenceVisible;

	mCornerX0Y0Z0->SetVisible(mFenceVisible);
	mCornerX0Y0Z1->SetVisible(mFenceVisible);
	mCornerX0Y1Z0->SetVisible(mFenceVisible);
	mCornerX0Y1Z1->SetVisible(mFenceVisible);
	mCornerX1Y0Z0->SetVisible(mFenceVisible);
	mCornerX1Y0Z1->SetVisible(mFenceVisible);
	mCornerX1Y1Z0->SetVisible(mFenceVisible);
	mCornerX1Y1Z1->SetVisible(mFenceVisible);
	mEdgeX0b00->SetVisible(mFenceVisible);
	mEdgeX0b01->SetVisible(mFenceVisible);
	mEdgeX0b10->SetVisible(mFenceVisible);
	mEdgeX0b11->SetVisible(mFenceVisible);
	mEdgeY0b00->SetVisible(mFenceVisible);
	mEdgeY0b01->SetVisible(mFenceVisible);
	mEdgeY0b10->SetVisible(mFenceVisible);
	mEdgeY0b11->SetVisible(mFenceVisible);
	mEdgeZ0b00->SetVisible(mFenceVisible);
	mEdgeZ0b01->SetVisible(mFenceVisible);
	mEdgeZ0b10->SetVisible(mFenceVisible);
	mEdgeZ0b11->SetVisible(mFenceVisible);
	mFaceX0->SetVisible(mFenceVisible);
	mFaceX1->SetVisible(mFenceVisible);
	mFaceY0->SetVisible(mFenceVisible);
	mFaceY1->SetVisible(mFenceVisible);
	mFaceZ0->SetVisible(mFenceVisible);
	mFaceZ1->SetVisible(mFenceVisible);
}

void Compartment::HandleSizeChanged(const vec<double, 3> &newSize)
{
	double width = X(newSize);
	double height = Y(newSize);
	double depth = Z(newSize);

	mInner->SetSize({{width - cInnerMargin2, height - cInnerMargin2, depth - cInnerMargin2}});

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

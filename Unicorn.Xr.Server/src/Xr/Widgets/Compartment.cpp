#include "Compartment.hpp"

#include <cmath>
#include <boost/qvm/vec_access.hpp>

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Fencing;

static const double cInnerMargin = 0.02;
static const double cInnerMargin2 = 2 * cInnerMargin;

Compartment::Compartment(shared_ptr<Widget> inner) :
	Widget("Compartment"),
	mInner(AddChild(inner)),
	mFence(AddChild(yield_shared(new Fence())))
{
	auto &&innerSize = mInner->GetSize();
	double width = X(innerSize);
	double height = Y(innerSize);
	double depth = Z(innerSize);

	AddSizeChangedHandler([this](auto &&, auto &&newSize) { HandleSizeChanged(newSize); });
	SetSize({{width + cInnerMargin2, height + cInnerMargin2, depth + cInnerMargin2}});
}

bool Compartment::GetGrabTargetable() const
{
	return true;
}

void Compartment::HandleGrabStarted(shared_ptr<Grab> grab)
{
}

void Compartment::HandleGrabEnded(shared_ptr<Grab> grab)
{
}

shared_ptr<Widget> Compartment::GetInnerWidget() const
{
	return mInner;
}

bool Compartment::GetFenceVisible() const
{
	return mFence->GetVisible();
}

void Compartment::SetFenceVisible(bool fenceVisible)
{
	mFence->SetVisible(fenceVisible);
}

void Compartment::HandleSizeChanged(const vec<double, 3> &newSize)
{
	double width = X(newSize);
	double height = Y(newSize);
	double depth = Z(newSize);

	mInner->SetSize({{width - cInnerMargin2, height - cInnerMargin2, depth - cInnerMargin2}});
	mFence->SetSize({{width, height, depth}});
}

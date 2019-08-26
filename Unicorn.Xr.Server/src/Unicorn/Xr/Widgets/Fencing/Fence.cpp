#define BOOST_BIND_NO_PLACEHOLDERS

#include "Fence.hpp"

#include "Corner.hpp"
#include "Edge.hpp"
#include "Face.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Xr::Widgets::Fencing;

Fence::Fence(utf8 name) :
	Widget(move(name)),
	mFenceTouchCount(0)
{
}

bool Fence::GetFenceIsBeingTouched()
{
	return mFenceTouchCount;
}

void Fence::HandlePieceIsTouchedChanged(bool oldPieceIsTouched, bool newPieceIsTouched)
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

unique_ptr<Corner> Fence::AddCornerUnowned()
{
	auto piece = AddChildUnowned(make_unique<Corner>());
	piece->AddGrabChangedHandler([this](auto &&g, auto &&b) { mPieceGrabChanged(g, b); });
	piece->AddIsBeingTouchedChangedHandler(bind(&Fence::HandlePieceIsTouchedChanged, this, _1, _2));

	return piece;
}

unique_ptr<Edge> Fence::AddEdgeUnowned()
{
	auto piece = AddChildUnowned(make_unique<Edge>());
	piece->AddGrabChangedHandler([this](auto &&g, auto &&b) { mPieceGrabChanged(g, b); });
	piece->AddIsBeingTouchedChangedHandler(bind(&Fence::HandlePieceIsTouchedChanged, this, _1, _2));

	return piece;
}

unique_ptr<Face> Fence::AddFaceUnowned()
{
	auto piece = AddChildUnowned(make_unique<Face>());
	//piece->AddGrabChangedHandler([this](auto &&g, auto &&b) { mPieceGrabChanged(g, b); });
	//piece->AddIsBeingTouchedChangedHandler(bind(&Fence::HandlePieceIsTouchedChanged, this, _1, _2));

	return piece;
}

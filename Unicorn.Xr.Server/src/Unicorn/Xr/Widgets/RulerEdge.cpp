#include "RulerEdge.hpp"

#include "RulerEnd.hpp"
#include "Unicorn/Xr/detail/Parts/Cube.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Widgets;

RulerInfo RulerEdge::CreateRuler()
{
	RulerInfo ruler;

	auto end0 = yield_shared(new RulerEnd());
	auto end1 = yield_shared(new RulerEnd());

	end0->mOpposite = end1;
	end1->mOpposite = end0;

	ruler.Edge = yield_shared(new RulerEdge(end0, end1));
	ruler.End0 = end0;
	ruler.End1 = end1;

	return ruler;
}

RulerEdge::RulerEdge(const shared_ptr<RulerEnd> &end0, const shared_ptr<RulerEnd> &end1) :
	Widget("Ruler Edge"),
	mCube(AddChild(yield_shared(new Cube(Material::Regular)))),
	mEnd0(end0),
	mEnd1(end1)
{
	SetSize(0.005, 0.005, 0.005);

	mEnd0.lock()->AddAbsolutePoseChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			if (o.Position != n.Position)
				Update();
		}
	);

	mEnd1.lock()->AddAbsolutePoseChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			if (o.Position != n.Position)
				Update();
		}
	);
}

pair<shared_ptr<RulerEnd>, shared_ptr<RulerEnd>> RulerEdge::GetEnds()
{
	return {mEnd0.lock(), mEnd1.lock()};
}

void RulerEdge::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	mCube->SetSize(newSize);
}

void RulerEdge::HandleThemeChanged()
{
	// TODO: Set Ruler Edge Size based on Theme
}

void RulerEdge::Update()
{
	auto end0 = mEnd0.lock();
	auto end1 = mEnd1.lock();

	auto v0 = end0->GetAbsolutePosition();
	auto v1 = end1->GetAbsolutePosition();

	auto delta = v1 - v0;

	SetSize(mag(delta) - 0.01, 0.005, 0.005);

	if (mag_sqr(delta) == 0)
		SetOrientation(boost::qvm::identity_quat<double>());
	else
	{
		normalize(delta);

		quat<double> orientation;

		const auto &crossed = cross(vec<double, 3>{1, 0, 0}, delta);
		X(orientation) = X(crossed);
		Y(orientation) = Y(crossed);
		Z(orientation) = Z(crossed);
		S(orientation) = sqrt(mag_sqr(delta)) + X(delta);

		SetOrientation(normalized(orientation));
	}

	SetPosition((v1 + v0)/2);

	end0->SetAbsoluteOrientation(GetOrientation());
	end1->SetAbsoluteOrientation(GetOrientation());
}

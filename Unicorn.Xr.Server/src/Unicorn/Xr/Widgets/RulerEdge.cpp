#include "RulerEdge.hpp"

#include "Unicorn/Xr/Reference/Metric.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Styling;

unique_ptr<RulerEdge> RulerEdge::CreateRuler()
{
	auto end0 = unique_ptr<RulerEnd>(new RulerEnd());
	auto end1 = unique_ptr<RulerEnd>(new RulerEnd());

	end0->mOpposite = end1.get();
	end1->mOpposite = end0.get();

	return unique_ptr<RulerEdge>(new RulerEdge(move(end0), move(end1)));
}

RulerEdge::RulerEdge(unique_ptr<RulerEnd> &&end0, unique_ptr<RulerEnd> &&end1) :
	Widget("Ruler Edge"),
	mCube(AddChildUnowned(make_unique<Cube>())),
	mEnd0(move(end0)),
	mEnd1(move(end1))
{
	SetSize(0.5*cm, 0.5*cm, 0.5*cm);

	// TODO: Switch to Space based from Absolute Pose based.

	mEnd0->AddAbsolutePoseChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			if (o.Position != n.Position)
				Update();
		}
	);

	mEnd1->AddAbsolutePoseChangedHandler
	(
		[this](auto &&o, auto &&n)
		{
			if (o.Position != n.Position)
				Update();
		}
	);
}

pair<RulerEnd*, RulerEnd*> RulerEdge::GetEnds()
{
	return { mEnd0.get(), mEnd1.get() };
}

void RulerEdge::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	mCube->SetSize(newSize);
}

void RulerEdge::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	// TODO: Set Ruler Edge Size based on Theme
	
	mCube->SetMaterial(newStyle.Model.AccentMaterial);
}

void RulerEdge::Update()
{
	auto v0 = mEnd0->GetAbsolutePosition();
	auto v1 = mEnd1->GetAbsolutePosition();

	auto delta = v1 - v0;

	SetSize(mag(delta) - 1*cm, 0.5*cm, 0.5*cm);

	vec<double, 3> deltaUnitless = delta / si::meters;

	if (mag_sqr(deltaUnitless) == 0)
		SetOrientation(boost::qvm::identity_quat<double>());
	else
	{
		normalize(deltaUnitless);

		quat<double> orientation;

		const auto &crossed = cross(vec<double, 3>{ 1, 0, 0 }, deltaUnitless);
		X(orientation) = X(crossed);
		Y(orientation) = Y(crossed);
		Z(orientation) = Z(crossed);
		S(orientation) = sqrt(mag_sqr(deltaUnitless)) + X(deltaUnitless);

		SetOrientation(normalized(orientation));
	}

	SetPosition((v1 + v0)/2);

	mEnd0->SetAbsoluteOrientation(GetOrientation());
	mEnd1->SetAbsoluteOrientation(GetOrientation());
}

/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "RulerEdge.hpp"

#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Styling;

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
	SetSpecifiedSize(0.5*cm, 0.5*cm, 0.5*cm);
}

pair<RulerEnd*, RulerEnd*> RulerEdge::GetEnds()
{
	return { mEnd0.get(), mEnd1.get() };
}

void RulerEdge::HandleParentChanged(Entity *oldParent, Entity *newParent)
{
	if (newParent)
	{
		mEnd0MovedConnection =
			mEnd0->GetSpace().AddRelativePoseChangedHandler
			(
				newParent->GetSpace(),
				[this](auto &&o, auto &&n)
				{
					if
					(
						(!o and n) or
						(o and !n) or
						((o and n) and o->Position != n->Position)
					)
						Update();
				}
			);

		mEnd1MovedConnection =
			mEnd1->GetSpace().AddRelativePoseChangedHandler
			(
				newParent->GetSpace(),
				[this](auto &&o, auto &&n)
				{
					if
					(
						(!o and n) or
						(o and !n) or
						((o and n) and o->Position != n->Position)
					)
						Update();
				}
			);

		Update();
	}
	else
	{
		mEnd0MovedConnection.disconnect();
		mEnd1MovedConnection.disconnect();
	}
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
	auto parentSpace = GetParent()->GetSpace();
	auto r0 = mEnd0->GetSpace().RelativeTo(parentSpace);
	auto r1 = mEnd1->GetSpace().RelativeTo(parentSpace);

	auto p0 = r0.GetPose();
	auto p1 = r1.GetPose();

	if (p0 and p1)
	{
		auto delta = p1->Position - p0->Position;

		SetSpecifiedSize(mag(delta) - 1*cm, 0.5*cm, 0.5*cm);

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

		SetPosition((p1->Position + p0->Position)/2);
		SetSpecifiedIsPresented(true);

		mEnd0->SetOrientation(p0->Orientation * GetOrientation());
		mEnd1->SetOrientation(p1->Orientation * GetOrientation());
	}
	else
		SetSpecifiedIsPresented(false);
}

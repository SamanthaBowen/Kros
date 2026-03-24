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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "SpaceRelationVariable.hpp"

using namespace std;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Geometry::detail;

SpaceRelationVariable::SpaceRelationVariable(Space subject, Space base) :
	mSubject(subject),
	mBase(base),
	mCurrentRelation(subject.RelativeTo(base))
{
	UpdateOriginsChangedConnections();
}

void SpaceRelationVariable::UpdateOriginsChangedConnections()
{
	// TODO: Make this more efficient.
	// TODO: Casual multithreading will break this very badly.

	mSubjectOriginsChangedConnections.clear();
	mBaseOriginsChangedConnections.clear();

	const auto commonOrigin = SpaceOrigin::GetCommonOrigin(mSubject.mOrigin, mBase.mOrigin);

	for (auto itr = mSubject.mOrigin; itr != commonOrigin; itr = itr->mOrigin)
	{
		mSubjectOriginsChangedConnections.push_back
		(
			itr->mChanged.connect
			(
				[this](bool originChanged)
				{
					if (originChanged)
						UpdateOriginsChangedConnections();

					UpdateRelation();
				}
			)
		);
	}

	for (auto itr = mBase.mOrigin; itr != commonOrigin; itr = itr->mOrigin)
	{
		mBaseOriginsChangedConnections.push_back
		(
			itr->mChanged.connect
			(
				[this](bool originChanged)
				{
					if (originChanged)
						UpdateOriginsChangedConnections();

					UpdateRelation();
				}
			)
		);
	}
}

void SpaceRelationVariable::UpdateRelation()
{
	const auto oldRelation = exchange(mCurrentRelation, mSubject.RelativeTo(mBase));

	mRelationChanged(oldRelation, mCurrentRelation);
}

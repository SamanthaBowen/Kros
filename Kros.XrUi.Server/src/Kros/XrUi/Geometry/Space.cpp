#include "Space.hpp"

using namespace std;
using namespace Kros::XrUi::Geometry;

SpaceRelation Space::RelativeTo(const Space &base) const
{
	// TODO: Use SpaceOrigin::GetCommonOrigin once it's more efficient.

	// Do both spaces have an origin?
	if (mOrigin and base.mOrigin)
	{
		// Recursive Implementation
		/*
		// Are they directly the same origin?
		if (mOrigin == base.mOrigin)
			return SpaceRelation::GetStaticRelation(mOffset.RelativeTo(base.mOffset));
		else if (mOrigin->GetIsRoot() and base.mOrigin->GetIsRoot())
			return SpaceRelation::GetNoRelation();
		else
		{
			// TODO: More efficiently find highest level common origin.

			const auto originSpace =
				mOrigin->GetIsRoot() ? Space(mOrigin) : Space(mOrigin->mOrigin);
			const auto baseOriginSpace =
				base.mOrigin->GetIsRoot() ? Space(base.mOrigin) : Space(base.mOrigin->mOrigin);

			const auto originsRelation = originSpace.RelativeTo(baseOriginSpace);

			const auto relation =
				mOrigin->GetIsRoot() ?
					SpaceRelation::GetStaticRelation(mOffset) :
					SpaceRelation::GetStaticRelation(mOffset).OffsetBy(mOrigin->mLastRelationReport.Value);
			const auto baseRelation =
				base.mOrigin->GetIsRoot() ?
					SpaceRelation::GetStaticRelation(base.mOffset) :
					SpaceRelation::GetStaticRelation(base.mOffset).OffsetBy(base.mOrigin->mLastRelationReport.Value);

			// (BY)^-1 AX = Y^-1 B^-1 A X = Y^-1 ( (B^-1 A) X )
			return originsRelation.OffsetBy(relation).RelativeTo(baseRelation);
		}
		*/
		
		const auto commonOrigin = SpaceOrigin::GetCommonOrigin(mOrigin, base.mOrigin);

		if (!commonOrigin)
			return SpaceRelation::GetNoRelation();

		// Iterative Implementation
		auto nextOrigin = mOrigin;
		auto nextBaseOrigin = base.mOrigin;
		auto relation = SpaceRelation::GetStaticRelation(mOffset);
		auto baseRelation = SpaceRelation::GetStaticRelation(base.mOffset);

		while (nextOrigin != commonOrigin)
		{
			relation = nextOrigin->mLastRelationReport.Value.OffsetBy(relation);
			nextOrigin = nextOrigin->mOrigin;
		}

		while (nextBaseOrigin != commonOrigin)
		{
			baseRelation = nextBaseOrigin->mLastRelationReport.Value.OffsetBy(baseRelation);
			nextBaseOrigin = nextBaseOrigin->mOrigin;
		}

		/*
		if (!nextOrigin->GetIsRoot())
		{
			relation = relation.OffsetBy(nextOrigin->mLastRelationReport.Value);
			nextOrigin = nextOrigin->mOrigin;
		}

		if (!nextBaseOrigin->GetIsRoot())
		{
			baseRelation = baseRelation.OffsetBy(nextBaseOrigin->mLastRelationReport.Value);
			nextBaseOrigin = nextBaseOrigin->mOrigin;
		}

		while (!nextOrigin->GetIsRoot() or !nextBaseOrigin->GetIsRoot())
		{
			if (!nextOrigin->GetIsRoot())
			{
				relation = nextOrigin->mLastRelationReport.Value.OffsetBy(relation);
				nextOrigin = nextOrigin->mOrigin;
			}

			if (!nextBaseOrigin->GetIsRoot())
			{
				baseRelation = nextBaseOrigin->mLastRelationReport.Value.OffsetBy(baseRelation);
				nextBaseOrigin = nextBaseOrigin->mOrigin;
			}
		}
		*/

		// Is the root shared? Or are the spaces unrelated?
		if (nextOrigin == nextBaseOrigin)
			return relation.RelativeTo(baseRelation);
		else
			return SpaceRelation::GetNoRelation();
	}
	else
		return SpaceRelation::GetNoRelation();
}

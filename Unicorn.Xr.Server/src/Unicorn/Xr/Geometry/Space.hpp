#ifndef Unicorn_Xr_Geometry_Space_hpp
#define Unicorn_Xr_Geometry_Space_hpp

#include <optional>
#include <boost/signals2/signal.hpp>
#include "SpaceRelation.hpp"

namespace Unicorn::Xr::Geometry
{
	class SpaceOrigin;

	namespace detail
	{
		class SpaceRelationVariable;
	}

	class Space
	{
		friend SpaceOrigin;
		friend detail::SpaceRelationVariable;

		public:
			Space();
			Space(const Space &other);
			Space(Space &&other);

			Space(std::shared_ptr<const SpaceOrigin> origin, const SpaceRelation &relation);

			Space &operator =(const Space &rhs);
			Space &operator =(Space &&rhs);

			Space OffsetBy(const SpaceRelation &relation) const;
			Space OffsetBy(const Pose &offset) const;

			SpaceRelation RelativeTo(const Space &base) const;
			std::optional<Pose> GetRelationPose(const Space &base) const;

			template <typename Handler>
			boost::signals2::connection AddRelationChangedHandler(const Space &base, Handler &&handler);
		private:
			std::shared_ptr<const SpaceOrigin> mOrigin;
			SpaceRelation mRelation;
	};
}

#include "SpaceOrigin.hpp"
#include "detail/SpaceRelationVariable.hpp"

namespace Unicorn::Xr::Geometry
{
	inline Space::Space() :
		mOrigin(nullptr),
		mRelation(SpaceRelation::GetNoRelation())
	{
	}

	inline Space::Space(const Space &other) :
		mOrigin(other.mOrigin),
		mRelation(other.mRelation)
	{
	}

	inline Space::Space(Space &&other) :
		mOrigin(std::move(other.mOrigin)),
		mRelation(other.mRelation)
	{
	}

	inline Space::Space(std::shared_ptr<const SpaceOrigin> origin, const SpaceRelation &offset) :
		mOrigin(origin),
		mRelation(origin ? offset : SpaceRelation::GetNoRelation())
	{
	}

	inline Space &Space::operator =(const Space &rhs)
	{
		mOrigin = rhs.mOrigin;
		mRelation = rhs.mRelation;
		return *this;
	}

	inline Space &Space::operator =(Space &&rhs)
	{
		swap(mOrigin, rhs.mOrigin);
		swap(mRelation, rhs.mRelation);
		return *this;
	}

	inline Space Space::OffsetBy(const SpaceRelation &offset) const
	{
		return Space(mOrigin, mRelation.OffsetBy(offset));
	}

	inline Space Space::OffsetBy(const Pose &offset) const
	{
		return Space(mOrigin, mRelation.OffsetBy(offset));
	}

	inline SpaceRelation Space::RelativeTo(const Space &base) const
	{
		// Do both spaces have an origin?
		if (mOrigin and base.mOrigin)
		{
			// Are they directly the same origin?
			if (mOrigin.get() == base.mOrigin.get())
				return mRelation.RelativeTo(base.mRelation);
			else if (mOrigin->GetIsRoot() and base.mOrigin->GetIsRoot())
				return SpaceRelation::GetNoRelation();
			else
			{
				const auto originSpace =
					mOrigin->GetIsRoot() ? mOrigin->GetPermanentSpace() : mOrigin->GetCurrentSpace();
				const auto baseOriginSpace =
					base.mOrigin->GetIsRoot() ? base.mOrigin->GetPermanentSpace() : base.mOrigin->GetCurrentSpace();

				const auto originRelation = originSpace.RelativeTo(baseOriginSpace);

				// (BY)^-1 AX = Y^-1 B^-1 A X = Y^-1 ( (B^-1 A) X )
				return originRelation.OffsetBy(mRelation).RelativeTo(base.mRelation);
			}
		}
		else
			return SpaceRelation::GetNoRelation();
	}

	inline std::optional<Pose> Space::GetRelationPose(const Space &base) const
	{
		return RelativeTo(base).GetPose();
	}

	template <typename Handler>
	boost::signals2::connection Space::AddRelationChangedHandler(const Space &base, Handler &&handler)
	{
		auto relationUniquePtr =
			std::unique_ptr<detail::SpaceRelationVariable>(new detail::SpaceRelationVariable(*this, base));
		const auto relationRaw = relationUniquePtr.get();

		return
			relationRaw->mRelationChanged.connect
			(
				detail::SpaceRelationChangedHandler<Handler>
				(
					std::move(relationUniquePtr),
					std::move(handler)
				)
			);
	}
}

#endif

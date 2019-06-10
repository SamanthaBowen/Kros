#ifndef Unicorn_Xr_Geometry_Space_hpp
#define Unicorn_Xr_Geometry_Space_hpp

#include <optional>
#include <boost/signals2/signal.hpp>
#include "Unicorn/Xr/Pose.hpp"

namespace Unicorn::Xr::Geometry
{
	class SpaceOrigin;

	namespace detail
	{
		class SpaceRelation;
	}

	class Space
	{
		friend SpaceOrigin;
		friend detail::SpaceRelation;

		public:
			Space();
			Space(const Space &other);
			Space(Space &&other);

			Space(std::shared_ptr<const SpaceOrigin> origin, const Pose &offset);

			Space &operator =(const Space &rhs);
			Space &operator =(Space &&rhs);

			Space OffsetBy(const Pose &offset) const;
			std::optional<Pose> RelativeTo(const Space &base) const;

			template <typename Handler>
			boost::signals2::connection AddRelationChangedHandler(const Space &base, Handler &&handler);
		private:
			std::shared_ptr<const SpaceOrigin> mOrigin;
			Pose mOffset;
	};
}

#include "SpaceOrigin.hpp"
#include "detail/SpaceRelation.hpp"

namespace Unicorn::Xr::Geometry
{
	inline Space::Space() :
		mOrigin(nullptr),
		mOffset(Pose())
	{
	}

	inline Space::Space(const Space &other) :
		mOrigin(other.mOrigin),
		mOffset(other.mOffset)
	{
	}

	inline Space::Space(Space &&other) :
		mOrigin(std::move(other.mOrigin)),
		mOffset(Pose())
	{
	}

	inline Space::Space(std::shared_ptr<const SpaceOrigin> origin, const Pose &offset) :
		mOrigin(origin),
		mOffset(origin ? offset : Pose())
	{
	}

	inline Space &Space::operator =(const Space &rhs)
	{
		mOrigin = rhs.mOrigin;
		mOffset = rhs.mOffset;
		return *this;
	}

	inline Space &Space::operator =(Space &&rhs)
	{
		swap(mOrigin, rhs.mOrigin);
		swap(mOffset, rhs.mOffset);
		return *this;
	}

	inline Space Space::OffsetBy(const Pose &offset) const
	{
		return Space(mOrigin, mOffset.OffsetBy(offset));
	}

	inline std::optional<Pose> Space::RelativeTo(const Space &base) const
	{
		// Do both spaces have an origin?
		if (mOrigin and base.mOrigin)
		{
			// Are they directly the same origin?
			if (mOrigin.get() == base.mOrigin.get())
				return mOffset.RelativeTo(base.mOffset);
			else if (mOrigin->GetIsRoot() and base.mOrigin->GetIsRoot())
				return std::nullopt;
			else
			{
				const auto originSpace =
					mOrigin->GetIsRoot() ? mOrigin->GetPermanentSpace() : mOrigin->GetCurrentSpace();
				const auto baseOriginSpace =
					base.mOrigin->GetIsRoot() ? base.mOrigin->GetPermanentSpace() : base.mOrigin->GetCurrentSpace();

				// Is there a relationship between the origins?
				if (const auto originPose = originSpace.RelativeTo(baseOriginSpace))
				{
					//
					// (BY)^-1 AX = Y^-1 B^-1 A X = Y^-1 ( (B^-1 A) X )
					return originPose->OffsetBy(mOffset).RelativeTo(base.mOffset);
				}
			}
		}

		return std::nullopt;
	}

	template <typename Handler>
	boost::signals2::connection Space::AddRelationChangedHandler(const Space &base, Handler &&handler)
	{
		auto relationUniquePtr = std::unique_ptr<detail::SpaceRelation>(new detail::SpaceRelation(*this, base));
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

#ifndef Kros_XrUi_Geometry_Space_hpp
#define Kros_XrUi_Geometry_Space_hpp

#include <optional>
#include <boost/signals2/signal.hpp>
#include "SpaceRelation.hpp"

namespace Kros::XrUi::Geometry
{
	class SpaceOrigin;

	namespace detail
	{
		class SpaceRelationVariable;
	}

	/*
		TODO:
		Is the error that results from not using special relativity critical?
		If Space does need to heed special relativity, does that make this unsuited for video games?
	*/

	//! \brief Represents a Pose with a frame of reference in 3D space that can be compared with other Spaces.
	class Space
	{
		friend SpaceOrigin;
		friend detail::SpaceRelationVariable;

		public:
			//! \brief Construct a disassociated Space that has no relation to any Space (including itself).
			Space();

			Space(const Space &other);
			Space(Space &&other);

			Space(std::shared_ptr<const SpaceOrigin> origin);
			Space(std::shared_ptr<const SpaceOrigin> origin, const Pose &pose);
			Space(const std::shared_ptr<SpaceOrigin> &origin);

			bool operator ==(const Space &rhs) const;
			bool operator !=(const Space &rhs) const;

			Space &operator =(const Space &rhs);
			Space &operator =(Space &&rhs);

			//! \brief Get a Space that shares the same frame of reference as this, but offset by the given Pose.
			Space OffsetBy(const Pose &offset) const;

			Space OffsetBy(Length x, Length y, Length z) const;

			/*!
				\brief Get the current SpaceRelation between this and the given base Space.

				SpaceRelation includes the current relative position, orientation, and other information when available.
			*/
			SpaceRelation RelativeTo(const Space &base) const;	// TODO: Rename to GetRelation?

			//! \brief Get the current Pose (if available) of this relative to the given base Space.
			std::optional<Pose> GetRelationPose(const Space &base) const;

			//! \brief Get the current position (if available) of this relative to the given base Space.
			std::optional<boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3>> GetRelationPosition(const Space &base) const;

			//! \brief Get the current orientation (if available) of this relative to the given base Space.
			std::optional<boost::qvm::quat<double>> GetRelationOrientation(const Space &base) const;

			/*!
				\brief Add a handler for the event that occurs when the relation between this and the given base Space changes.

				\param handler A function object with the signiture `void (const SpaceRelation &oldValue, const SpaceRelation &newValue)`.
			*/
			template <typename Handler>
			boost::signals2::connection AddRelationChangedHandler(const Space &base, Handler &&handler) const;

			/*!
				\brief Add a handler for the event that occurs when the Pose of this relative to the given base Space changes.

				\param handler A function object with the signiture `void (const std::optional<Pose> &oldValue, const std::optional<Pose> &newValue)`.
			*/
			template <typename Handler>
			boost::signals2::connection AddRelativePoseChangedHandler(const Space &base, Handler &&handler) const;
		private:
			std::shared_ptr<const SpaceOrigin> mOrigin;
			Pose mOffset;
	};
}

#include "SpaceOrigin.hpp"
#include "detail/SpaceRelationVariable.hpp"

namespace Kros::XrUi::Geometry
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
		mOrigin(std::exchange(other.mOrigin, nullptr)),
		mOffset(std::exchange(other.mOffset, Pose()))
	{
	}

	inline Space::Space(std::shared_ptr<const SpaceOrigin> origin) :
		mOrigin(origin),
		mOffset(Pose())
	{
	}

	inline Space::Space(std::shared_ptr<const SpaceOrigin> origin, const Pose &offset) :
		mOrigin(origin),
		mOffset(origin ? offset : Pose())
	{
	}

	inline Space::Space(const std::shared_ptr<SpaceOrigin> &origin) :
		mOrigin(origin),
		mOffset(Pose())
	{
	}

	inline bool Space::operator ==(const Space &rhs) const
	{
		return
			(mOrigin == rhs.mOrigin) and
			(mOffset == rhs.mOffset);
	}

	inline bool Space::operator !=(const Space &rhs) const
	{
		return
			(mOrigin != rhs.mOrigin) or
			(mOffset != rhs.mOffset);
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
		if (mOrigin)
			return Space(mOrigin, mOffset.OffsetBy(offset));
		else
			return *this;
	}

	inline Space Space::OffsetBy(Length x, Length y, Length z) const
	{
		return OffsetBy(Pose(x, y, z));
	}

	inline SpaceRelation Space::RelativeTo(const Space &base) const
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
			
			// Iterative Implementation
			auto nextOrigin = mOrigin;
			auto nextBaseOrigin = base.mOrigin;
			auto relation = SpaceRelation::GetStaticRelation(mOffset);
			auto baseRelation = SpaceRelation::GetStaticRelation(base.mOffset);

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

			// Is the root shared? Or are the spaces unrelated?
			if (nextOrigin == nextBaseOrigin)
				return relation.RelativeTo(baseRelation);
			else
				return SpaceRelation::GetNoRelation();
		}
		else
			return SpaceRelation::GetNoRelation();
	}

	inline std::optional<Pose> Space::GetRelationPose(const Space &base) const
	{
		return RelativeTo(base).GetPose();
	}

	inline std::optional<boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3>> Space::GetRelationPosition(const Space &base) const
	{
		return RelativeTo(base).Position;
	}

	inline std::optional<boost::qvm::quat<double>> Space::GetRelationOrientation(const Space &base) const
	{
		return RelativeTo(base).Orientation;
	}

	template <typename Handler>
	inline boost::signals2::connection Space::AddRelationChangedHandler(const Space &base, Handler &&handler) const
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

	template <typename Handler>
	inline boost::signals2::connection Space::AddRelativePoseChangedHandler(const Space &base, Handler &&handler) const
	{
		return
			AddRelationChangedHandler
			(
				base,
				[handler { std::move(handler) }] (const SpaceRelation &oldRelation, const SpaceRelation &newRelation)
				{
					return handler(oldRelation.GetPose(), newRelation.GetPose());
				}
			);
	}
}

#endif

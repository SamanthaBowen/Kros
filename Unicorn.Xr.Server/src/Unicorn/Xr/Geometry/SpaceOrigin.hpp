#include "Space.hpp"

#ifndef Unicorn_Xr_Geometry_SpaceOrigin_hpp
#define Unicorn_Xr_Geometry_SpaceOrigin_hpp

#include <memory>
#include <boost/signals2/signal.hpp>
#include "SpaceRelationReport.hpp"

namespace Unicorn::Xr::Geometry
{
	class Space;

	namespace detail
	{
		class SpaceRelationVariable;
	}

	class SpaceOrigin :
		public std::enable_shared_from_this<SpaceOrigin>
	{
		friend Space;
		friend detail::SpaceRelationVariable;

		public:
			SpaceOrigin();

			operator Space() const;

			bool GetIsRoot() const;

			void Update(Space origin, SpaceRelationReport relationReport);
			void Update(Space origin, SpaceRelation relation);
			void UpdateNull();
		private:
			static std::shared_ptr<const SpaceOrigin> GetCommonOrigin
			(
				const std::shared_ptr<const SpaceOrigin> &left,
				const std::shared_ptr<const SpaceOrigin> &right
			);

			std::shared_ptr<const SpaceOrigin> mOrigin;
			SpaceRelationReport mLastRelationReport;

			// HACK: This is mutable so that it can be subscribed to via const references.
			// TODO: Move mChanged to non-const SpaceOriginImpl
			mutable boost::signals2::signal<void (bool originChanged)> mChanged;

			std::shared_ptr<const SpaceOrigin> GetCommonOrigin(const std::shared_ptr<const SpaceOrigin> &other) const;
	};

	inline SpaceOrigin::operator Space() const
	{
		return Space(shared_from_this());
	}

	inline bool SpaceOrigin::GetIsRoot() const
	{
		return (mOrigin == nullptr);
	}

	inline void SpaceOrigin::Update(Space origin, SpaceRelation relation)
	{
		Update(origin, SpaceRelationReport(std::chrono::steady_clock::now(), relation));
	}

	inline void SpaceOrigin::UpdateNull()
	{
		Update(Space(), SpaceRelation::GetNoRelation());
	}
}

#endif

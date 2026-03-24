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

#include "Space.hpp"

#ifndef Kros_XrUi_Geometry_SpaceOrigin_hpp
#define Kros_XrUi_Geometry_SpaceOrigin_hpp

#include <memory>
#include <boost/signals2/signal.hpp>
#include "SpaceRelationReport.hpp"

namespace Kros::XrUi::Geometry
{
	class Space;

	namespace detail
	{
		class SpaceRelationVariable;
	}

	//! \brief A mutable origin for Spaces.
	class SpaceOrigin :
		public std::enable_shared_from_this<SpaceOrigin>
	{
		friend Space;
		friend detail::SpaceRelationVariable;

		public:
			SpaceOrigin();

			//! \brief Implicitly cast to a Space that always has no offset from this.
			operator Space() const;

			//! \brief Get whether this is not the child of any other SpaceOrigin.
			bool GetIsRoot() const;

			//! \brief Post a report with the SpaceRelation between this and the given origin Space at a certain time.
			void Update(Space origin, SpaceRelationReport relationReport);

			//! \brief Generate and post a report with the SpaceRelation between this and the given origin Space at the current time.
			void Update(Space origin, SpaceRelation relation);

			//! \brief Generate and post a report with no relation with any Space.
			void UpdateNull();
		private:
			static std::shared_ptr<const SpaceOrigin> GetCommonOrigin
			(
				const std::shared_ptr<const SpaceOrigin>& left,
				const std::shared_ptr<const SpaceOrigin>& right
			);

			std::shared_ptr<const SpaceOrigin> mOrigin;
			SpaceRelationReport mLastRelationReport;

			// HACK: This is mutable so that it can be subscribed to via const references.
			// TODO: Move mChanged to non-const SpaceOriginImpl
			mutable boost::signals2::signal<void (bool originChanged)> mChanged;

			std::shared_ptr<const SpaceOrigin> GetCommonOrigin(const std::shared_ptr<const SpaceOrigin>& other) const;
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

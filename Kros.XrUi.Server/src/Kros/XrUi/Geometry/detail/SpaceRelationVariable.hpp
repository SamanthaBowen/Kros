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

#include "../Space.hpp"

#ifndef Kros_XrUi_Geometry_detail_SpaceRelationVariable_hpp
#define Kros_XrUi_Geometry_detail_SpaceRelationVariable_hpp

#include <optional>
#include <boost/signals2/signal.hpp>
#include "../SpaceRelation.hpp"

namespace Kros::XrUi::Geometry
{
	namespace detail
	{
		class SpaceRelationVariable
		{
			friend Space;

			private:
				Space mSubject;
				Space mBase;
				SpaceRelation mCurrentRelation;

				boost::signals2::signal
				<
					void (const SpaceRelation &oldRelation, const SpaceRelation &newRelation)
				>
				mRelationChanged;

				std::vector<boost::signals2::scoped_connection> mSubjectOriginsChangedConnections;
				std::vector<boost::signals2::scoped_connection> mBaseOriginsChangedConnections;

				SpaceRelationVariable(Space subject, Space base);

				void UpdateOriginsChangedConnections();
				void UpdateRelation();
		};

		template <typename InternalHandler>
		class SpaceRelationChangedHandler
		{
			friend Space;

			public:
				SpaceRelationChangedHandler(const SpaceRelationChangedHandler &other) = default;
				SpaceRelationChangedHandler(SpaceRelationChangedHandler &&other) = default;

				std::invoke_result_t
				<
					InternalHandler,
					const SpaceRelation &,
					const SpaceRelation &
				>
				operator ()(const SpaceRelation &oldRelation, const SpaceRelation &newRelation);
			private:
				SpaceRelationChangedHandler
				(
					std::unique_ptr<SpaceRelationVariable> &&relationVariable,
					InternalHandler &&internalHandler
				);

				std::shared_ptr<SpaceRelationVariable> mRelationVariable;
				InternalHandler mHandler;
		};

		template <typename InternalHandler>
		SpaceRelationChangedHandler<InternalHandler>::SpaceRelationChangedHandler
		(
			std::unique_ptr<SpaceRelationVariable> &&relationVariable,
			InternalHandler &&internalHandler
		) :
			mRelationVariable(std::move(relationVariable)),
			mHandler(std::move(internalHandler))
		{
		}

		template <typename InternalHandler>
		std::invoke_result_t<InternalHandler, const SpaceRelation &, const SpaceRelation &>
		SpaceRelationChangedHandler<InternalHandler>::operator ()
		(
			const SpaceRelation &oldRelation,
			const SpaceRelation &newRelation
		)
		{
			return mHandler(oldRelation, newRelation);
		}
	}
}

#endif

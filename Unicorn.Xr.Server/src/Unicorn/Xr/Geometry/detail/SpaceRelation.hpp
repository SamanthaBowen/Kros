#include "../Space.hpp"

#ifndef Unicorn_Xr_Geometry_detail_SpaceRelation_hpp
#define Unicorn_Xr_Geometry_detail_SpaceRelation_hpp

#include <optional>
#include <boost/signals2/signal.hpp>
#include "Unicorn/Xr/Pose.hpp"

namespace Unicorn::Xr::Geometry
{
	namespace detail
	{
		class SpaceRelation
		{
			friend Space;

			private:
				Space mSubject;
				Space mBase;
				std::optional<Pose> mCurrentRelation;

				boost::signals2::signal<void (const std::optional<Pose> &oldRelation, const std::optional<Pose> &newRelation)> mRelationChanged;
				boost::signals2::scoped_connection mSubjectOriginsChangedConnection;
				boost::signals2::scoped_connection mBaseOriginsChangedConnection;

				SpaceRelation(Space subject, Space base);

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
					const std::optional<Pose> &,
					const std::optional<Pose> &
				>
				operator ()(const std::optional<Pose> &oldRelation, const std::optional<Pose> &newRelation);
			private:
				SpaceRelationChangedHandler(std::unique_ptr<SpaceRelation> &&relation, InternalHandler &&internalHandler);

				std::shared_ptr<SpaceRelation> mRelation;
				InternalHandler mHandler;
		};

		template <typename InternalHandler>
		SpaceRelationChangedHandler<InternalHandler>::SpaceRelationChangedHandler(std::unique_ptr<SpaceRelation> &&relation, InternalHandler &&internalHandler) :
			mRelation(std::move(relation)),
			mHandler(std::move(internalHandler))
		{
		}

		template <typename InternalHandler>
		std::invoke_result_t
		<
			InternalHandler,
			const std::optional<Pose> &,
			const std::optional<Pose> &
		>
		SpaceRelationChangedHandler<InternalHandler>::operator ()(const std::optional<Pose> &oldRelation, const std::optional<Pose> &newRelation)
		{
			return mHandler(oldRelation, newRelation);
		}
	}
}

#endif

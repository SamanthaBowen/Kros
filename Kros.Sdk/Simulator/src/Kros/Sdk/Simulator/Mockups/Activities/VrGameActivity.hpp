#ifndef Kros_Sdk_Simulator_Mockups_Activities_VrGameActivity_hpp
#define Kros_Sdk_Simulator_Mockups_Activities_VrGameActivity_hpp

#include "Kros/Sdk/Simulator/Mockups/VrActivity.hpp"
#include "Kros/Sdk/Simulator/Mockups/VrGame/World.hpp"

namespace Kros::Sdk::Simulator::Mockups::Activities
{
	//! \brief Activity for playing the mockup sword duel game.
	class VrGameActivity :
		public VrActivity
	{
		public:
			VrGameActivity(ActivityIntent intent);
		private:
			enum class BowState
			{
				None,
				Upright,
				MidbowDownward,
				Bowed,
				MidbowUpward,
			};

			std::shared_ptr<VrGame::World> mWorld;
			boost::signals2::scoped_connection mViewerMoved;
			boost::signals2::scoped_connection mViewerPalmMoved;

			BowState mViewerBowState;

			VrGameActivity(ActivityIntent intent, std::shared_ptr<VrGame::World> world);

			virtual void HandleWindowChanged(ActivityWindow *oldWindow, ActivityWindow *newWindow) override;

			void HandleViewerMoved(const XrUi::Geometry::SpaceRelation &oldRelation, const XrUi::Geometry::SpaceRelation &newRelation);
			void HandleViewerPalmMoved(const XrUi::Geometry::SpaceRelation &oldRelation, const XrUi::Geometry::SpaceRelation &newRelation);
	};
}

#endif

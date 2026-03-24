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

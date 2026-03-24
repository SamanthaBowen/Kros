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

#ifndef Kros_Sdk_Simulator_Mockups_RlMarker_hpp
#define Kros_Sdk_Simulator_Mockups_RlMarker_hpp

#include "Kros/Sdk/Simulator/RlPoint.hpp"

#include "MinimalWindow.hpp"

namespace Kros::Sdk::Simulator::Mockups
{
	class Station;

	namespace Orbiting
	{
		class Orbit;
	}

	//! \brief A Window that serves as a virtual reality marker for a RlPoint.
	class RlMarker :
		public MinimalWindow
	{
		friend Mockups::Station;

		private:
			Station* mStation;
			Viewers::SimulatorViewer* mViewer;
			Orbiting::Orbit* mStationOrbit;
			std::shared_ptr<const RlPoint> mPoint;

			boost::signals2::scoped_connection mPointPositioningChangedConnection;

			RlMarker(Station *station, std::shared_ptr<const RlPoint> point);

			virtual bool GetPointingTargetableImpl() const override;

			void UpdatePose();
			void HandlePointPositioningChanged(const RlPositioning &oldPositioning, const RlPositioning &newPositioning);
	};
}

#endif

#ifndef Unicorn_Sdk_Simulator_Mockups_RlMarker_hpp
#define Unicorn_Sdk_Simulator_Mockups_RlMarker_hpp

#include "Unicorn/Sdk/Simulator/RlPoint.hpp"

#include "MinimalWindow.hpp"

namespace Unicorn::Sdk::Simulator::Mockups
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
			Station *mStation;
			Viewers::SimulatorViewer *mViewer;
			Orbiting::Orbit *mStationOrbit;
			std::shared_ptr<const RlPoint> mPoint;

			boost::signals2::scoped_connection mPointPositioningChangedConnection;

			RlMarker(Station *station, std::shared_ptr<const RlPoint> point);

			virtual bool GetPointingTargetableImpl() const override;

			void UpdatePose();
			void HandlePointPositioningChanged(const RlPositioning &oldPositioning, const RlPositioning &newPositioning);
	};
}

#endif

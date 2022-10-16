#ifndef Kros_Sdk_Simulator_Mockups_Statuses_MediaControlStatus_hpp
#define Kros_Sdk_Simulator_Mockups_Statuses_MediaControlStatus_hpp

#include <Kros/Aux/Graphics/Colors/Color.hpp>

#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>

#include "StatusSection.hpp"

namespace Kros::Sdk::Simulator::Mockups::MediaControl
{
	class Player;
}

namespace Kros::Sdk::Simulator::Mockups::Statuses
{
	//! \brief Status section for controlling media playback.
	class MediaControlStatus :
		public StatusSection
	{
		public:
			MediaControlStatus(Viewers::SimulatorViewer *viewer);
		private:
			boost::signals2::scoped_connection mPlayerChangedConnection;

			void HandlePlayerChanged(const MediaControl::Player* newPlayer);
	};
}

#endif

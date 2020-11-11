#ifndef Unicorn_Sdk_Simulator_Mockups_MediaPlayer_Playlist_hpp
#define Unicorn_Sdk_Simulator_Mockups_MediaPlayer_Playlist_hpp

#include <Unicorn/Utils/ObservableContainers/observable_list.hpp>

#include "Track.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::MediaPlayer
{
	//! \brief Mutable media track playlist.
	class Playlist :
		public Utils::ObservableContainers::observable_list<Track>
	{
	};
}

#endif

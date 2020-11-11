#ifndef Unicorn_Sdk_Simulator_Mockups_MediaPlayer_PlaylistTable_hpp
#define Unicorn_Sdk_Simulator_Mockups_MediaPlayer_PlaylistTable_hpp

#include <Unicorn/Xr/Widgets/Features/Table.hpp>

#include "Playlist.hpp"
#include "Player.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::MediaPlayer
{
	//! \brief Feature bound to Playlist.
	class PlaylistTable :
		public Xr::Widgets::Features::Table<std::shared_ptr<Playlist>>
	{
		public:
			PlaylistTable(std::shared_ptr<Xr::Sources::Source<std::shared_ptr<Player>>> playerSource);
		private:
			Xr::Sources::WrapperSource<std::shared_ptr<Player>> mPlayerSource;

			void HandlePlayerChanged
			(
				const std::optional<std::shared_ptr<Player>> &oldPlayer,
				const std::optional<std::shared_ptr<Player>> &newPlayer
			);
	};
}

#endif

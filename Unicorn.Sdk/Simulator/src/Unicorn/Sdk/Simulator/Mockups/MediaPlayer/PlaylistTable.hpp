#ifndef Unicorn_Sdk_Simulator_Mockups_MediaPlayer_PlaylistTable_hpp
#define Unicorn_Sdk_Simulator_Mockups_MediaPlayer_PlaylistTable_hpp

#include <Unicorn/Xr/Widgets/Features/Table.hpp>

#include "../MediaControl/Playlist.hpp"
#include "../MediaControl/Player.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::MediaPlayer
{
	//! \brief Feature bound to Playlist.
	class PlaylistTable :
		public Xr::Widgets::Features::Table<std::shared_ptr<MediaControl::Playlist>>
	{
		public:
			PlaylistTable(std::shared_ptr<Xr::Sources::Source<std::shared_ptr<MediaControl::Player>>> playerSource);
		private:
			Xr::Sources::WrapperSource<std::shared_ptr<MediaControl::Player>> mPlayerSource;

			void HandlePlayerChanged
			(
				const std::optional<std::shared_ptr<MediaControl::Player>> &oldPlayer,
				const std::optional<std::shared_ptr<MediaControl::Player>> &newPlayer
			);
	};
}

#endif

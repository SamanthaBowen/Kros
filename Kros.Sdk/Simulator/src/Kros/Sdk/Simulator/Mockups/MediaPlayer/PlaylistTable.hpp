#ifndef Kros_Sdk_Simulator_Mockups_MediaPlayer_PlaylistTable_hpp
#define Kros_Sdk_Simulator_Mockups_MediaPlayer_PlaylistTable_hpp

#include <Kros/XrUi/Widgets/Features/Table.hpp>

#include "../MediaControl/Playlist.hpp"
#include "../MediaControl/Player.hpp"

namespace Kros::Sdk::Simulator::Mockups::MediaPlayer
{
	//! \brief Feature bound to Playlist.
	class PlaylistTable :
		public XrUi::Widgets::Features::Table<std::shared_ptr<MediaControl::Playlist>>
	{
		public:
			PlaylistTable(std::shared_ptr<XrUi::Sources::Source<std::shared_ptr<MediaControl::Player>>> playerSource);
		private:
			XrUi::Sources::WrapperSource<std::shared_ptr<MediaControl::Player>> mPlayerSource;

			void HandlePlayerChanged
			(
				const std::optional<std::shared_ptr<MediaControl::Player>> &oldPlayer,
				const std::optional<std::shared_ptr<MediaControl::Player>> &newPlayer
			);
	};
}

#endif

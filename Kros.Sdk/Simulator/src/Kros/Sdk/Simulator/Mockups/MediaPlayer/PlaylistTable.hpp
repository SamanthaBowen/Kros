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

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

#ifndef Kros_Sdk_Simulator_Mockups_MediaControl_Player_hpp
#define Kros_Sdk_Simulator_Mockups_MediaControl_Player_hpp

#include <atomic>
#include <boost/signals2/signal.hpp>

#include "Playlist.hpp"

namespace Kros::Sdk::Simulator::Mockups::MediaControl
{
	//! \brief Mockup media player object.
	class Player
	{
		public:
			using PlaylistChangedHandler = void(const std::shared_ptr<Playlist> &, const std::shared_ptr<Playlist> &);
			using IsPlayingChangedHandler = void(bool, bool);
			using CurrentTrackTimeChangedHandler = void(std::chrono::duration<double>, std::chrono::duration<double>);
			using CurrentTrackChangedHandler = void(Playlist::const_iterator, Playlist::const_iterator);

			Player();
			~Player();

			std::shared_ptr<Playlist> GetPlaylist();
			void SetPlaylist(std::shared_ptr<Playlist> playlist);
			Playlist::const_iterator GetCurrentTrackIterator();
			void SetCurrentTrackIterator(Playlist::const_iterator currentTrackIterator);
			std::chrono::duration<double> GetCurrentTrackTime();
			void SetCurrentTrackTime(std::chrono::duration<double> currentTrackTime);
			bool GetIsPlaying();
			void SetIsPlaying(bool isPlaying);
			void Stop();

			boost::signals2::connection
			AddPlaylistChangedHandler
			(std::function<PlaylistChangedHandler> handler);

			boost::signals2::connection
			AddIsPlayingChangedHandler
			(std::function<IsPlayingChangedHandler> handler);

			boost::signals2::connection
			AddCurrentTrackTimeChangedHandler
			(std::function<CurrentTrackTimeChangedHandler> handler);

			boost::signals2::connection
			AddCurrentTrackChangedHandler
			(std::function<CurrentTrackChangedHandler> handler);
		private:
			class Impl;

			std::unique_ptr<Impl> mImpl;
			std::shared_ptr<Playlist> mPlaylist;
			Playlist::const_iterator mCurrentTrackIterator;

			std::atomic_bool mHasStateChanged;
			std::atomic_bool mHasCurrentTrackTimeChanged;
			
			boost::signals2::signal<PlaylistChangedHandler> mPlaylistChanged;
			boost::signals2::signal<IsPlayingChangedHandler> mIsPlayingChanged;
			boost::signals2::signal<CurrentTrackTimeChangedHandler> mCurrentTrackTimeChanged;
			boost::signals2::signal<CurrentTrackChangedHandler> mCurrentTrackChanged;

			void OnStateChanged();
			void OnCurrentTrackTimeChanged();
			void HandleTrackEndReached();
	};
}

#endif

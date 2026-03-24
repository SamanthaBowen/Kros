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

#ifndef Kros_Sdk_Simulator_Mockups_MediaControl_TrackSource_hpp
#define Kros_Sdk_Simulator_Mockups_MediaControl_TrackSource_hpp

#include <memory>
#include <optional>
#include <Kros/XrUi/Sources/Source.hpp>

#include "Playlist.hpp"
#include "Track.hpp"

namespace Kros::Sdk::Simulator::Mockups::MediaControl
{
	class TrackSource :
		public XrUi::Sources::Source<const Track *>
	{
		public:
			TrackSource
			(
				std::shared_ptr<XrUi::Sources::Source<std::shared_ptr<Playlist>>> playlistSource,
				std::shared_ptr<XrUi::Sources::Source<Playlist::const_iterator>> currentTrackIteratorSource
			);

			virtual bool CanGetValue() const override final;
			virtual const Track *const GetValue() const override final;
			virtual const std::optional<const Track *> TryGetValue() const override final;

			virtual bool CanSetValue() const override final;
			virtual void SetValue(const Track *const &track) override final;
			virtual bool TrySetValue(const Track *const &track) override final;

			virtual boost::signals2::connection AddValueChangedHandler(const ValueChangedHandler &handler);
		private:
			std::shared_ptr<XrUi::Sources::Source<std::shared_ptr<Playlist>>> mPlaylistSource;
			std::shared_ptr<XrUi::Sources::Source<Playlist::const_iterator>> mCurrentTrackIteratorSource;

			boost::signals2::signal<void (const std::optional<const Track *> &oldTrack, const std::optional<const Track *> &newTrack)> mValueChanged;

			boost::signals2::scoped_connection mPlaylistChangedConnection;
			boost::signals2::scoped_connection mCurrentTrackIteratorChangedConnection;
	};
}

#endif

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

#define BOOST_MOVE_USE_STANDARD_LIBRARY_MOVE

#include "TrackSource.hpp"

#include <Kros/Utils/deref.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::XrUi::Sources;
using namespace Kros::Sdk::Simulator::Mockups::MediaControl;

namespace
{
	optional<const Track *> GetTrack
	(
		const shared_ptr<Playlist> &playlist, const optional<Playlist::const_iterator> &trackIterator
	)
	{
		if (trackIterator)
		{
			if
			(
				(*trackIterator != Playlist::const_iterator()) and
				(*trackIterator != deref(playlist).end())
			)
				return &**trackIterator;
			else
				return nullopt;
		}
		else
			return nullopt;
	}

	optional<const Track *> GetTrack
	(
		const optional<shared_ptr<Playlist>> &playlist, const optional<Playlist::const_iterator> &trackIterator
	)
	{
		if (playlist)
			return GetTrack(*playlist, trackIterator);
		else
			return nullopt;
	}
}

TrackSource::TrackSource
(
	shared_ptr<Source<shared_ptr<Playlist>>> playlistSource,
	shared_ptr<Source<Playlist::const_iterator>> currentTrackIteratorSource
) :
	mPlaylistSource(move(playlistSource)),
	mCurrentTrackIteratorSource(move(currentTrackIteratorSource))
{
	mPlaylistChangedConnection =
		mPlaylistSource->AddValueChangedHandler
		(
			[this](const auto &o, const auto &n)
			{
				const auto currentTrackIterator = mCurrentTrackIteratorSource->TryGetValue();

				mValueChanged(GetTrack(o, currentTrackIterator), GetTrack(n, currentTrackIterator));
			}
		);
	
	mCurrentTrackIteratorChangedConnection =
		mCurrentTrackIteratorSource->AddValueChangedHandler
		(
			[this](const auto &o, const auto &n)
			{
				const auto playlist = mPlaylistSource->TryGetValue();

				mValueChanged(GetTrack(playlist, o), GetTrack(playlist, n));
			}
		);
}

bool TrackSource::CanGetValue() const
{
	return TryGetValue().has_value();
}

const Track *const TrackSource::GetValue() const
{
	return TryGetValue().value();
}

const optional<const Track *> TrackSource::TryGetValue() const
{
	if (const auto playlist = mPlaylistSource->TryGetValue())
		return GetTrack(*playlist, mCurrentTrackIteratorSource->TryGetValue());
	else
		return nullopt;
}

bool TrackSource::CanSetValue() const
{
	return false;
}

void TrackSource::SetValue(const Track *const &)
{
	throw logic_error("Read only source.");
}

bool TrackSource::TrySetValue(const Track *const &)
{
	return false;
}

boost::signals2::connection TrackSource::AddValueChangedHandler(const ValueChangedHandler &handler)
{
	return mValueChanged.connect(move(handler));
}

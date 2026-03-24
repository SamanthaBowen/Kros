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

#include "Player.hpp"

#include <Kros/XrUi/XrUiSession.hpp>

#include "detail/Vlc.hpp"
#include "detail/TrackImpl.hpp"

using namespace std;
using namespace std::chrono;
using namespace Kros::XrUi;
using namespace Kros::Sdk::Simulator::Mockups::MediaControl;

class Player::Impl
{
	public:
		libvlc_media_player_t* Vlc;

		libvlc_callback_t VlcStateChangedCallback;
		libvlc_callback_t VlcTimeChangedCallback;
		libvlc_callback_t VlcEndReached;

		Impl();
		~Impl();
};

Player::Impl::Impl() :
	Vlc(libvlc_media_player_new(detail::GetVlcInstance()))
{
}

Player::Impl::~Impl()
{
	libvlc_media_player_release(Vlc);
}

Player::Player() :
	mImpl(make_unique<Impl>()),
	mHasStateChanged(false),
	mHasCurrentTrackTimeChanged(false)
{
	mImpl->VlcStateChangedCallback =
		[](const libvlc_event_t* event, void* data)
		{
			static_cast<Player*>(data)->OnStateChanged();
		};

	mImpl->VlcTimeChangedCallback =
		[](const libvlc_event_t* event, void* data)
		{
			static_cast<Player*>(data)->OnCurrentTrackTimeChanged();
		};

	mImpl->VlcEndReached =
		[](const libvlc_event_t* event, void* data)
		{
			static_cast<Player*>(data)->HandleTrackEndReached();
		};

	const auto vlcEventManager = libvlc_media_player_event_manager(mImpl->Vlc);
	libvlc_event_attach(vlcEventManager, libvlc_MediaPlayerPlaying, mImpl->VlcStateChangedCallback, this);
	libvlc_event_attach(vlcEventManager, libvlc_MediaPlayerPaused, mImpl->VlcStateChangedCallback, this);
	libvlc_event_attach(vlcEventManager, libvlc_MediaPlayerStopped, mImpl->VlcStateChangedCallback, this);
	libvlc_event_attach(vlcEventManager, libvlc_MediaPlayerTimeChanged, mImpl->VlcTimeChangedCallback, this);
	libvlc_event_attach(vlcEventManager, libvlc_MediaPlayerEndReached, mImpl->VlcEndReached, this);
}

Player::~Player()
{
	const auto vlcEventManager = libvlc_media_player_event_manager(mImpl->Vlc);
	libvlc_event_detach(vlcEventManager, libvlc_MediaPlayerEndReached, mImpl->VlcEndReached, this);
	libvlc_event_detach(vlcEventManager, libvlc_MediaPlayerTimeChanged, mImpl->VlcTimeChangedCallback, this);
	libvlc_event_detach(vlcEventManager, libvlc_MediaPlayerStopped, mImpl->VlcStateChangedCallback, this);
	libvlc_event_detach(vlcEventManager, libvlc_MediaPlayerPaused, mImpl->VlcStateChangedCallback, this);
	libvlc_event_detach(vlcEventManager, libvlc_MediaPlayerPlaying, mImpl->VlcStateChangedCallback, this);
}

shared_ptr<Playlist> Player::GetPlaylist()
{
	return mPlaylist;
}

void Player::SetPlaylist(shared_ptr<Playlist> playlist)
{
	auto oldPlaylist = exchange(mPlaylist, playlist);
	SetCurrentTrackIterator(mPlaylist->begin());

	mPlaylistChanged(oldPlaylist, playlist);
}

Playlist::const_iterator Player::GetCurrentTrackIterator()
{
	return mCurrentTrackIterator;
}

void Player::SetCurrentTrackIterator(Playlist::const_iterator currentTrackIterator)
{
	auto playNext = GetIsPlaying();
	auto oldTrack = exchange(mCurrentTrackIterator, currentTrackIterator);

	if (mPlaylist and (currentTrackIterator != mPlaylist->end()))
		libvlc_media_player_set_media(mImpl->Vlc, currentTrackIterator->mImpl->Vlc);
	else
	{
		libvlc_media_player_set_media(mImpl->Vlc, nullptr);
		playNext = false;
	}

	mCurrentTrackChanged(oldTrack, mCurrentTrackIterator);

	if (playNext)
		SetIsPlaying(true);
	else
		Stop();
}

duration<double> Player::GetCurrentTrackTime()
{
	return duration_cast<duration<double>>(milliseconds(libvlc_media_player_get_time(mImpl->Vlc)));
}

void Player::SetCurrentTrackTime(duration<double> currentTrackTime)
{
	constexpr auto zeroDuration = duration<double>::zero();

	if (mCurrentTrackIterator != mPlaylist->end())
		currentTrackTime = clamp(currentTrackTime, zeroDuration, mCurrentTrackIterator->GetLength());
	else
		currentTrackTime = zeroDuration;

	libvlc_media_player_set_time(mImpl->Vlc, duration_cast<milliseconds>(currentTrackTime).count());
}

bool Player::GetIsPlaying()
{
	return libvlc_media_player_is_playing(mImpl->Vlc);
}

void Player::SetIsPlaying(bool isPlaying)
{
	if (isPlaying)
		libvlc_media_player_play(mImpl->Vlc);
	libvlc_media_player_set_pause(mImpl->Vlc, !isPlaying);
}

void Player::Stop()
{
	libvlc_media_player_stop(mImpl->Vlc);
}

boost::signals2::connection Player::AddPlaylistChangedHandler(function<PlaylistChangedHandler> handler)
{
	return mPlaylistChanged.connect(move(handler));
}

boost::signals2::connection Player::AddIsPlayingChangedHandler(function<IsPlayingChangedHandler> handler)
{
	return mIsPlayingChanged.connect(move(handler));
}

boost::signals2::connection Player::AddCurrentTrackTimeChangedHandler(function<CurrentTrackTimeChangedHandler> handler)
{
	return mCurrentTrackTimeChanged.connect(move(handler));
}

boost::signals2::connection Player::AddCurrentTrackChangedHandler(function<CurrentTrackChangedHandler> handler)
{
	return mCurrentTrackChanged.connect(move(handler));
}

void Player::OnStateChanged()
{
	if (!atomic_exchange(&mHasStateChanged, true))
	{
		XrUiSession::GetInstance().BeginInvokeOnUiThread
		(
			[this]()
			{
				if (atomic_exchange(&mHasStateChanged, false))
				{
					const auto isPlaying = GetIsPlaying();
					mIsPlayingChanged(isPlaying, isPlaying);

					const auto currentTrackTime = GetCurrentTrackTime();
					mCurrentTrackTimeChanged(currentTrackTime, currentTrackTime);
				}
			}
		);
	}
}

void Player::OnCurrentTrackTimeChanged()
{
	if (!atomic_exchange(&mHasCurrentTrackTimeChanged, true))
	{
		XrUiSession::GetInstance().BeginInvokeOnUiThread
		(
			[this]()
			{
				if (atomic_exchange(&mHasCurrentTrackTimeChanged, false))
				{
					const auto currentTrackTime = GetCurrentTrackTime();
					mCurrentTrackTimeChanged(currentTrackTime, currentTrackTime);
				}
			}
		);
	}
}

void Player::HandleTrackEndReached()
{
	XrUiSession::GetInstance().BeginInvokeOnUiThread
	(
		[this]()
		{
			auto trackIter = GetCurrentTrackIterator();
			++trackIter;

			SetCurrentTrackIterator(move(trackIter));

			if (mPlaylist and (trackIter != mPlaylist->end()))
				SetIsPlaying(true);
		}
	);
}

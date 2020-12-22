#include "Player.hpp"

using namespace std;
using namespace std::chrono;
using namespace Unicorn::Sdk::Simulator::Mockups::MediaControl;

Player::Player() :
	mCurrentTrackTime(duration<double>::zero()),
	mIsPlaying(false)
{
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
	auto oldTrack = exchange(mCurrentTrackIterator, currentTrackIterator);
	SetCurrentTrackTime(duration<double>::zero());

	mCurrentTrackChanged(oldTrack, mCurrentTrackIterator);
}

duration<double> Player::GetCurrentTrackTime()
{
	return mCurrentTrackTime;
}

void Player::SetCurrentTrackTime(duration<double> currentTrackTime)
{
	constexpr auto zeroDuration = duration<double>::zero();

	std::chrono::duration<double> oldCurrentTrackTime;

	if (mCurrentTrackIterator != mPlaylist->end())
		oldCurrentTrackTime = exchange(mCurrentTrackTime, clamp(currentTrackTime, zeroDuration, mCurrentTrackIterator->GetLength()));
	else
		oldCurrentTrackTime = exchange(mCurrentTrackTime, zeroDuration);

	mCurrentTrackTimeChanged(oldCurrentTrackTime, mCurrentTrackTime);
}

bool Player::GetIsPlaying()
{
	return mIsPlaying;
}

void Player::SetIsPlaying(bool isPlaying)
{
	auto oldIsPlaying = exchange(mIsPlaying, isPlaying);

	mIsPlayingChanged(oldIsPlaying, mIsPlaying);
}

void Player::Stop()
{
	SetIsPlaying(false);
	SetCurrentTrackTime(duration<double>::zero());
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

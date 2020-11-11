#ifndef Unicorn_Sdk_Simulator_Mockups_MediaPlayer_Player_hpp
#define Unicorn_Sdk_Simulator_Mockups_MediaPlayer_Player_hpp

#include <boost/signals2/signal.hpp>

#include "Playlist.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::MediaPlayer
{
	//! \brief Mockup media player object.
	class Player
	{
		public:
			using PlaylistChangedHandler = void(const std::shared_ptr<Playlist> &, const std::shared_ptr<Playlist> &);
			using IsPlayingChangedHandler = void(bool, bool);
			using CurrentTrackTimeChangedHandler = void(double, double);
			using CurrentTrackChangedHandler = void(Playlist::const_iterator, Playlist::const_iterator);

			Player();

			std::shared_ptr<Playlist> GetPlaylist();
			void SetPlaylist(std::shared_ptr<Playlist> playlist);
			Playlist::const_iterator GetCurrentTrackIterator();
			void SetCurrentTrackIterator(Playlist::const_iterator currentTrackIterator);
			double GetCurrentTrackTime();
			void SetCurrentTrackTime(double currentTrackTime);
			bool GetIsPlaying();
			void SetIsPlaying(bool isPlaying);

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
			std::shared_ptr<Playlist> mPlaylist;
			Playlist::const_iterator mCurrentTrackIterator;

			boost::signals2::signal<PlaylistChangedHandler> mPlaylistChanged;
			boost::signals2::signal<IsPlayingChangedHandler> mIsPlayingChanged;
			boost::signals2::signal<CurrentTrackTimeChangedHandler> mCurrentTrackTimeChanged;
			boost::signals2::signal<CurrentTrackChangedHandler> mCurrentTrackChanged;

			double mCurrentTrackTime;
			bool mIsPlaying;
	};

	inline Player::Player() :
		mCurrentTrackTime(0),
		mIsPlaying(false)
	{
	}

	inline std::shared_ptr<Playlist> Player::GetPlaylist()
	{
		return mPlaylist;
	}

	inline void Player::SetPlaylist(std::shared_ptr<Playlist> playlist)
	{
		auto oldPlaylist = std::exchange(mPlaylist, playlist);
		SetCurrentTrackIterator(mPlaylist->begin());

		mPlaylistChanged(oldPlaylist, playlist);
	}

	inline Playlist::const_iterator Player::GetCurrentTrackIterator()
	{
		return mCurrentTrackIterator;
	}

	inline void Player::SetCurrentTrackIterator(Playlist::const_iterator currentTrackIterator)
	{
		auto oldTrack = std::exchange(mCurrentTrackIterator, currentTrackIterator);
		SetCurrentTrackTime(0);

		mCurrentTrackChanged(oldTrack, mCurrentTrackIterator);
	}

	inline double Player::GetCurrentTrackTime()
	{
		return mCurrentTrackTime;
	}

	inline void Player::SetCurrentTrackTime(double currentTrackTime)
	{
		double oldCurrentTrackTime;

		if (mCurrentTrackIterator != mPlaylist->end())
			oldCurrentTrackTime = std::exchange(mCurrentTrackTime, std::clamp(currentTrackTime, 0.0, mCurrentTrackIterator->GetLength()));
		else
			oldCurrentTrackTime = std::exchange(mCurrentTrackTime, 0);

		mCurrentTrackTimeChanged(oldCurrentTrackTime, mCurrentTrackTime);
	}

	inline bool Player::GetIsPlaying()
	{
		return mIsPlaying;
	}

	inline void Player::SetIsPlaying(bool isPlaying)
	{
		auto oldIsPlaying = std::exchange(mIsPlaying, isPlaying);

		mIsPlayingChanged(oldIsPlaying, mIsPlaying);
	}

	inline boost::signals2::connection Player::AddPlaylistChangedHandler(std::function<PlaylistChangedHandler> handler)
	{
		return mPlaylistChanged.connect(std::move(handler));
	}

	inline boost::signals2::connection Player::AddIsPlayingChangedHandler(std::function<IsPlayingChangedHandler> handler)
	{
		return mIsPlayingChanged.connect(std::move(handler));
	}

	inline boost::signals2::connection Player::AddCurrentTrackTimeChangedHandler(std::function<CurrentTrackTimeChangedHandler> handler)
	{
		return mCurrentTrackTimeChanged.connect(std::move(handler));
	}

	inline boost::signals2::connection Player::AddCurrentTrackChangedHandler(std::function<CurrentTrackChangedHandler> handler)
	{
		return mCurrentTrackChanged.connect(std::move(handler));
	}
}

#endif

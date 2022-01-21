#include "MediaPlayerActivity.hpp"

#include <filesystem>
#include <Kros/XrUi/Reference/Colors.hpp>

#include "../MediaPlayer/PlayerPanel.hpp"

using namespace std;
using namespace std::chrono_literals;
using namespace Kros::XrUi::Reference;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Activities;
using namespace Kros::Sdk::Simulator::Mockups::MediaControl;
using namespace Kros::Sdk::Simulator::Mockups::MediaPlayer;

namespace
{
	shared_ptr<Playlist> OpenPlaylist()
	{
		auto playlist = make_shared<Playlist>(ActivityResource({ "Demo Playlist" }));

		for (const auto& playlistDirectoryEntry : filesystem::directory_iterator("data/playlist"))
		{
			if (playlistDirectoryEntry.is_regular_file())
				playlist->push_back(Track(playlistDirectoryEntry.path()));
		}

		return playlist;
	}

	const shared_ptr<Playlist> &GetPlaylist()
	{
		static shared_ptr<Playlist> playlist = OpenPlaylist();

		return playlist;
	}

	shared_ptr<Player> CreatePlayer()
	{
		auto player = make_shared<Player>();
		player->SetPlaylist(GetPlaylist());

		return player;
	}

	const shared_ptr<Player> &GetPlayer()
	{
		static shared_ptr<Player> player = CreatePlayer();

		return player;
	}
}

MediaPlayerActivity::MediaPlayerActivity(ActivityIntent intent) :
	Activity("Demo Playlist", WebOrange, move(intent))
{
	SetWidget(make_unique<PlayerPanel>(GetPlayer()));
}

void MediaPlayerActivity::HandleWindowChanged(ActivityWindow *oldWindow, ActivityWindow *newWindow)
{
	const auto viewer = newWindow->GetStation()->GetViewer();

	viewer->SetPlayer(GetPlayer());
}

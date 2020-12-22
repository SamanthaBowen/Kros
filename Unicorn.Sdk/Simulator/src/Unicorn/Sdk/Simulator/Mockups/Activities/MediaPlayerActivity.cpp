#include "MediaPlayerActivity.hpp"

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

#include "../MediaPlayer/PlayerPanel.hpp"

using namespace std;
using namespace std::chrono_literals;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Activities;
using namespace Unicorn::Sdk::Simulator::Mockups::MediaControl;
using namespace Unicorn::Sdk::Simulator::Mockups::MediaPlayer;
using namespace Unicorn::Sdk::Simulator::Reference;

namespace
{
	shared_ptr<Playlist> OpenPlaylist()
	{
		auto playlist = make_shared<Playlist>(ActivityResource({ "Demo Playlist" }));

		playlist->push_back(Track("Judgement Day", "Dragonforce", "Reaching into Infinity", 6min + 13s));
		playlist->push_back(Track("Fighting of the Spirit", "S.S.H.", "BLAST FROM THE PAST", 4min + 10s));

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

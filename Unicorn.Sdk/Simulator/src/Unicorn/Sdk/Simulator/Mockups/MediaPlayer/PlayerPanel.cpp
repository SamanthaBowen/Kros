#include "PlayerPanel.hpp"

#include "PlaylistTable.hpp"

#include <Unicorn/Xr/Reference/Metric.hpp>

#include <Unicorn/Xr/Sources/AdapterSource.hpp>
#include <Unicorn/Xr/Sources/FallbackedSource.hpp>
#include <Unicorn/Xr/Sources/PropertySource.hpp>
#include <Unicorn/Xr/Sources/SubpropertySource.hpp>

#include <Unicorn/Xr/Widgets/Expandable.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include <Unicorn/Xr/Widgets/Features/ProcedureButton.hpp>
#include <Unicorn/Xr/Widgets/Features/ScalarSlider.hpp>
#include <Unicorn/Xr/Widgets/Features/TextField.hpp>
#include <Unicorn/Xr/Widgets/Features/TextLineField.hpp>
#include <Unicorn/Xr/Widgets/Features/ToggleButton.hpp>

#include "../MediaControl/PlayerControl.hpp"
#include "../MediaControl/TrackSource.hpp"

using namespace std;
using namespace std::chrono;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups::MediaControl;
using namespace Unicorn::Sdk::Simulator::Mockups::MediaPlayer;

namespace
{
	template <typename T, typename U>
	shared_ptr<Source<T>> MakeFallbackSource(shared_ptr<Source<T>> mainSource, U &&fallbackValue)
	{
		return make_shared<FallbackedSource<T>>(move(mainSource), forward<U>(fallbackValue));
	}
}

PlayerPanel::PlayerPanel() :
	PlayerPanel(shared_ptr<Player>(nullptr))
{
}

PlayerPanel::PlayerPanel(shared_ptr<Player> player) :
	PlayerPanel(make_shared<StorageSource<shared_ptr<Player>>>(move(player)))
{
}

PlayerPanel::PlayerPanel(shared_ptr<Source<shared_ptr<Player>>> source) :
	WrapperFeature("Player Panel", move(source), make_unique<LinearContainer>(LinearGravitySpec::Center))
{
	shared_ptr<Source<shared_ptr<Player>>> playerS = shared_ptr<Source<shared_ptr<Player>>>(GetWrapperSource(), [](auto &&) {});

	auto playlistS =
		MakeSubpropertySource(playerS, &Player::GetPlaylist, &Player::SetPlaylist, &Player::AddPlaylistChangedHandler);

	shared_ptr<Source<Playlist::const_iterator>> currentTrackIterS =
		MakeSubpropertySource(playerS, &Player::GetCurrentTrackIterator, &Player::SetCurrentTrackIterator, &Player::AddCurrentTrackChangedHandler);

	shared_ptr<Source<const Track *>> currentTrackS =
		make_shared<TrackSource>(playlistS, currentTrackIterS);

	{
		auto artistS = MakeFallbackSource<utf8>(MakeSubpropertySource(currentTrackS, &Track::GetArtist, nullptr, nullptr), "---");
		auto titleS = MakeFallbackSource<utf8>(MakeSubpropertySource(currentTrackS, &Track::GetTitle, nullptr, nullptr), "---");

		auto expandablePlaylistTable =
			make_unique<Expandable>
			(
				"Playlist",
				[artistS, titleS]()
				{
					auto currentTrackPanel =
						make_unique<LinearContainer>(DirectionSpec::NextLine);

					currentTrackPanel->AddWidget(make_unique<Label>("Artist Field", artistS));
					currentTrackPanel->AddWidget(make_unique<Label>("Title Field", titleS));

					return currentTrackPanel;
				},
				[playerS, playlistS]()
				{
					auto playlistTable = make_unique<PlaylistTable>(playerS);
					playlistTable->SetSource(playlistS);

					return playlistTable;
				}
			);
		mInnerWidget->AddWidget(move(expandablePlaylistTable));
	}

	mInnerWidget->AddWidget(make_unique<PlayerControl>(playerS));
}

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

#include "PlayerPanel.hpp"

#include "PlaylistTable.hpp"

#include <Kros/XrUi/Reference/MeasurementUnits.hpp>

#include <Kros/XrUi/Sources/AdapterSource.hpp>
#include <Kros/XrUi/Sources/FallbackedSource.hpp>
#include <Kros/XrUi/Sources/PropertySource.hpp>
#include <Kros/XrUi/Sources/SubpropertySource.hpp>

#include <Kros/XrUi/Widgets/Expandable.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>
#include <Kros/XrUi/Widgets/Features/ProcedureButton.hpp>
#include <Kros/XrUi/Widgets/Features/ScalarSlider.hpp>
#include <Kros/XrUi/Widgets/Features/TextField.hpp>
#include <Kros/XrUi/Widgets/Features/TextLineField.hpp>
#include <Kros/XrUi/Widgets/Features/ToggleButton.hpp>

#include "../MediaControl/PlayerControl.hpp"
#include "../MediaControl/TrackSource.hpp"

using namespace std;
using namespace std::chrono;
using namespace boost::qvm;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Mockups::MediaControl;
using namespace Kros::Sdk::Simulator::Mockups::MediaPlayer;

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

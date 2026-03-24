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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "PlaylistTable.hpp"

#include <functional>

#include "Kros/XrUi/Sources/PropertySource.hpp"
#include "Kros/XrUi/Sources/SubpropertySource.hpp"
#include "Kros/XrUi/Widgets/Features/Label.hpp"
#include "Kros/XrUi/Widgets/Features/Table.hpp"
#include "Kros/XrUi/Widgets/Features/TextField.hpp"
#include "Kros/XrUi/Widgets/Features/TextLineField.hpp"
#include "Kros/XrUi/Widgets/Features/ToggleButton.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;

using namespace Kros::Utils;
using namespace Kros::Utils::ObservableContainers;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Mockups::MediaControl;
using namespace Kros::Sdk::Simulator::Mockups::MediaPlayer;

namespace
{
	utf8 FromTimeToString(double time)
	{
		int minutes = time / 60;
		int seconds = fmod(time, 60);

		return
			((minutes < 10) ? ("0" + to_string(minutes)) : to_string(minutes)) +
			":" +
			((seconds < 10) ? ("0" + to_string(seconds)) : to_string(seconds));
	}

	shared_ptr<AdapterSource<utf8>> AdaptToString(shared_ptr<Source<double>> source)
	{
		return
			make_shared<AdapterSource<utf8>>
			(
				source,
				&FromTimeToString,
				nullptr
			);
	}

	unique_ptr<Label> MakeLabel(shared_ptr<Source<utf8>> source)
	{
		auto label = make_unique<Label>(move(source));
		label->SetSpecifiedSize(SizeLengthContainerRatio(1));
		label->SetAlignment
		(
			Layout::Alignment
			(
				Layout::AlignmentMode::AutoLogical,
				{
					Layout::LinearAlignment::Start,
					Layout::LinearAlignment::Center,
					Layout::LinearAlignment::End
				}
			)
		);
		return label;
	}
}

PlaylistTable::PlaylistTable(shared_ptr<Source<shared_ptr<Player>>> playerSource) :
	Table("Playlist Table"),
	mPlayerSource(move(playerSource))
{
	mPlayerSource.AddValueChangedHandler(bind(&PlaylistTable::HandlePlayerChanged, this, _1, _2));

	// TODO: Should time be right/end algined as opposed to left/start aligned?

	AddAttribute
	(
		"\u23F5",
		[this](auto &&trackItr)
		{
			return
				static_pointer_cast<Source<bool>>
				(
					MakeSubpropertySource
					(
						shared_ptr<Source<shared_ptr<Player>>>(&mPlayerSource, [](auto &&) {}),
						[trackItr](const shared_ptr<Player> &player)
						{
							return (trackItr == player->GetCurrentTrackIterator());
						},
						[this, trackItr](const shared_ptr<Player> &player, const bool &play)
						{
							if (play)
							{
								const auto &playerPlaylist = player->GetPlaylist();
								const auto &playlist = GetValue();

								if (playerPlaylist != playlist)
									player->SetPlaylist(GetValue());

								player->SetCurrentTrackIterator(trackItr);
							}
							else
							{
								auto playlist = GetValue();

								player->SetIsPlaying(false);
								player->SetPlaylist(playlist);
								player->SetCurrentTrackIterator(playlist->end());
							}
						},
						[trackItr](const shared_ptr<Player> &player, auto &&handler)
						{
							return
								player->AddCurrentTrackChangedHandler
								(
									[trackItr, handler](auto &&oldTrack, auto &&newTrack)
									{
										handler(trackItr == oldTrack, trackItr == newTrack);
									}
								);
						}
					)
				);
		},
		[](auto &&source)
		{
			auto label =
				make_unique<Label>
				(
					make_shared<AdapterSource<utf8>>
					(
						source,
						[](bool val) { return val ? "\u23F5"s : " "s; },
						nullptr
					)
				);

			auto button = make_unique<ToggleButton>("Button", source, move(label));

			return move(button);
		}
	);
	AddAttribute
	(
		"Title",
		[](auto&& trackItr)
		{
			return make_shared<PropertySource<utf8>>([trackItr](){ return trackItr->GetTitle(); }, nullptr, nullptr);
		},
		&MakeLabel
	);
	AddAttribute
	(
		"Length",
		[](auto&& trackItr)
		{
			return make_shared<PropertySource<double>>([trackItr](){ return trackItr->GetLength().count(); }, nullptr, nullptr);
		},
		[](auto&& source)
		{
			return MakeLabel(AdaptToString(move(source)));
		}
	);
	AddAttribute
	(
		"Artist",
		[](auto&& trackItr)
		{
			return make_shared<PropertySource<utf8>>([trackItr](){ return trackItr->GetArtist(); }, nullptr, nullptr);
		},
		&MakeLabel
	);
	AddAttribute
	(
		"Album",
		[](auto&& trackItr)
		{
			return make_shared<PropertySource<utf8>>([trackItr](){ return trackItr->GetAlbum(); }, nullptr, nullptr);
		},
		&MakeLabel
	);
}

void PlaylistTable::HandlePlayerChanged
(
	const optional<shared_ptr<Player>> &oldPlayer,
	const optional<shared_ptr<Player>> &newPlayer
)
{
}

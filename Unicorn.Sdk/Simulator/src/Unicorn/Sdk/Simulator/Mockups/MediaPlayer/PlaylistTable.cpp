#define BOOST_BIND_NO_PLACEHOLDERS

#include "PlaylistTable.hpp"

#include <functional>

#include "Unicorn/Xr/Flow/ContentDirection.hpp"
#include "Unicorn/Xr/Sources/PropertySource.hpp"
#include "Unicorn/Xr/Sources/SubpropertySource.hpp"
#include "Unicorn/Xr/Widgets/Features/Label.hpp"
#include "Unicorn/Xr/Widgets/Features/Table.hpp"
#include "Unicorn/Xr/Widgets/Features/TextField.hpp"
#include "Unicorn/Xr/Widgets/Features/TextLineField.hpp"
#include "Unicorn/Xr/Widgets/Features/ToggleButton.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::ObservableContainers;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups::MediaPlayer;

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
}

PlaylistTable::PlaylistTable(shared_ptr<Source<shared_ptr<Player>>> playerSource) :
	Table("Playlist Table"),
	mPlayerSource(move(playerSource))
{
	mPlayerSource.AddValueChangedHandler(bind(&PlaylistTable::HandlePlayerChanged, this, _1, _2));

	// TODO: Fix crash caused by clicking > attribute button when it's already toggled true.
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
		// TODO: Have ToggleButton accept a faceWidget argument.
		[](auto &&source)
		{
			const auto label =
				make_shared<Label>
				(
					make_shared<AdapterSource<utf8>>
					(
						source,
						[](bool val) { return val ? "\u23F5"s : " "s; },
						nullptr
					)
				);

			// TODO: Have ToggleButton accept a faceWidget argument.
			auto button = make_unique<ToggleButton>("Button", source);

			button->SetFaceWidget(label);
			return move(button);
		}
	);
	AddAttribute
	(
		"Title",
		[](auto &&trackItr)
		{
			return make_shared<PropertySource<utf8>>([trackItr](){ return trackItr->GetTitle(); }, nullptr, nullptr);
		},
		[](auto &&source)
		{
			return make_unique<Label>(source);
		}
	);
	AddAttribute
	(
		"Length",
		[](auto &&trackItr)
		{
			return make_shared<PropertySource<double>>([trackItr](){ return trackItr->GetLength(); }, nullptr, nullptr);
		},
		[](auto &&source)
		{
			return make_unique<Label>(AdaptToString(source));
		}
	);
	AddAttribute
	(
		"Artist",
		[](auto &&trackItr)
		{
			return make_shared<PropertySource<utf8>>([trackItr](){ return trackItr->GetArtist(); }, nullptr, nullptr);
		},
		[](auto &&source)
		{
			return make_unique<Label>(source);
		}
	);
	AddAttribute
	(
		"Album",
		[](auto &&trackItr)
		{
			return make_shared<PropertySource<utf8>>([trackItr](){ return trackItr->GetAlbum(); }, nullptr, nullptr);
		},
		[](auto &&source)
		{
			return make_unique<Label>(source);
		}
	);
}

void PlaylistTable::HandlePlayerChanged
(
	const optional<shared_ptr<Player>> &oldPlayer,
	const optional<shared_ptr<Player>> &newPlayer
)
{
}

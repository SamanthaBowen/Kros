#include "PlayerPanel.hpp"

#include "PlaylistTable.hpp"

#include "Unicorn/Xr/Flow/ContentDirection.hpp"

#include "Unicorn/Xr/Sources/AdapterSource.hpp"
#include "Unicorn/Xr/Sources/PropertySource.hpp"
#include "Unicorn/Xr/Sources/SubpropertySource.hpp"

#include "Unicorn/Xr/Widgets/Expandable.hpp"
#include "Unicorn/Xr/Widgets/Features/Label.hpp"
#include "Unicorn/Xr/Widgets/Features/ProcedureButton.hpp"
#include "Unicorn/Xr/Widgets/Features/SliderBar.hpp"
#include "Unicorn/Xr/Widgets/Features/TextField.hpp"
#include "Unicorn/Xr/Widgets/Features/TextLineField.hpp"
#include "Unicorn/Xr/Widgets/Features/ToggleButton.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Tests::MediaPlayer;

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

	utf8 GetPlayButtonText(bool isPlaying)
	{
		return isPlaying ? "\u23F8"s : "\u23F5"s;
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

	bool IsTrackIteratorValid(const std::shared_ptr<Source<std::shared_ptr<Playlist>>> &playlistSource, const Playlist::const_iterator &trackIterator)
	{
		if (playlistSource->CanGetValue())
		{
			const auto &playlist = deref(playlistSource->GetValue());

			return
				(trackIterator != Playlist::const_iterator()) &&
				(trackIterator != playlist.end());
		}
		else
			return false;
	}
}

PlayerPanel::PlayerPanel() :
	Feature("Player Panel"),
	mPanel(AddChild(make_shared<LinearPanel>()))
{
	mPanel->SetAllowUserArrangement(false);
	mPanel->SetGravity(ContentLinearPosition::Center);

	mPanel->AddMinimumSizeChangedHandler([this](auto &&o, auto &&n) { SetMinimumSize(n); });
	mPanel->AddPreferredSizeChangedHandler([this](auto &&o, auto &&n) { SetPreferredSize(n); });
	mPanel->AddMaximumSizeChangedHandler([this](auto &&o, auto &&n) { SetMaximumSize(n); });

	shared_ptr<Source<shared_ptr<Player>>> playerS = shared_ptr<Source<shared_ptr<Player>>>(GetWrapperSource(), [](auto &&) {});

	auto playlistS = MakeSubpropertySource(playerS, &Player::GetPlaylist, &Player::SetPlaylist, nullptr);
	shared_ptr<Source<Playlist::const_iterator>> currentTrackS =
		MakeSubpropertySource(playerS, &Player::GetCurrentTrackIterator, &Player::SetCurrentTrackIterator, &Player::AddCurrentTrackChangedHandler);
	auto titleS =
		MakeSubpropertySource
		(
			currentTrackS, &Track::GetTitle, nullptr, nullptr,
			[playlistS](auto &&trackItr) { return IsTrackIteratorValid(playlistS, trackItr); }
		);
	auto artistS =
		MakeSubpropertySource
		(
			currentTrackS, &Track::GetArtist, nullptr, nullptr,
			[playlistS](auto &&trackItr) { return IsTrackIteratorValid(playlistS, trackItr); }
		);

	auto expandablePlaylistTable =
		yield_shared
		(
			new Expandable
			(
				"Playlist",
				[artistS, titleS]()
				{
					auto currentTrackPanel =
						yield_shared
						(
							new LinearPanel(ContentDirection::NextLine)
						);

					auto artistF = yield_shared(new Label("Artist Field", artistS));
					currentTrackPanel->AddWidget(artistF);

					auto titleF = yield_shared(new Label("Title Field", titleS));
					currentTrackPanel->AddWidget(titleF);

					return currentTrackPanel;
				},
				[playerS, playlistS]()
				{
					auto playlistTable = yield_shared(new PlaylistTable(playerS));
					playlistTable->SetSource
					(
						MakeSubpropertySource
						(
							playerS,
							&Player::GetPlaylist,
							&Player::SetPlaylist,
							&Player::AddPlaylistChangedHandler
						)
					);
					return playlistTable;
				}
			)
		);
	mPanel->AddWidget(expandablePlaylistTable);

	auto lengthS =
		MakeSubpropertySource
		(
			currentTrackS, &Track::GetLength, nullptr, nullptr,
			[playlistS](auto &&trackItr) { return IsTrackIteratorValid(playlistS, trackItr); }
		);

	auto seekC = yield_shared(new LinearPanel("Seeking Panel"));
	seekC->SetAllowUserArrangement(false);
	seekC->SetDirection(ContentDirection::Next);
	mPanel->AddWidget(seekC);

	auto timeS = MakeSubpropertySource(playerS, &Player::GetCurrentTrackTime, &Player::SetCurrentTrackTime, &Player::AddCurrentTrackTimeChangedHandler);
	auto timeF = yield_shared(new Label("Time Field", AdaptToString(timeS)));
	seekC->AddWidget(timeF, ContentAlignment::CenterStart);

	auto timeSliderF = yield_shared(new SliderBar("Seekbar"));
	timeSliderF->SetMinimum(0.0);
	timeSliderF->SetMaximumSource(lengthS);
	timeSliderF->SetSource(timeS);
	timeSliderF->SetDirection(ContentDirection::Next);
	seekC->AddWidget(timeSliderF, ContentAlignment::Center, LinearPanel::AlongSizeMode::Max);

	auto lengthF = yield_shared(new Label("Length Field", AdaptToString(lengthS)));
	seekC->AddWidget(lengthF, ContentAlignment::CenterEnd);

	auto controlsC = yield_shared(new LinearPanel("Controls Panel"));
	controlsC->SetAllowUserArrangement(false);
	controlsC->SetDirection(ContentDirection::Next);
	controlsC->SetGravity(ContentLinearPosition::Start);
	mPanel->AddWidget(controlsC);

	auto playingS = MakeSubpropertySource(playerS, &Player::GetIsPlaying, &Player::SetIsPlaying, &Player::AddIsPlayingChangedHandler);
	auto playPauseL =
		yield_shared
		(
			new Label
			(
				"Play/Pause Label",
				make_shared<AdapterSource<utf8>>
				(
					static_pointer_cast<Source<bool>>(playingS),
					&GetPlayButtonText,
					nullptr
				)
			)
		);

	playPauseL->SetAlignment(ContentAlignment::CenterBack);
	auto playPauseButton = yield_shared(new ToggleButton("Play/Pause Button", playingS));
	playPauseButton->SetFaceWidget(playPauseL);
	controlsC->AddWidget(playPauseButton);

	auto stopL = yield_shared(new Label("Stop Label", "\u23F9"));
	stopL->SetAlignment(ContentAlignment::CenterBack);

	auto stopButton =
		yield_shared
		(
			new ProcedureButton
			(
				"Stop Button",
				[playingS, timeS]()
				{
					playingS->SetValue(false);
					timeS->SetValue(0.0);
				}
			)
		);

	stopButton->SetFaceWidget(stopL);
	controlsC->AddWidget(stopButton);
}

void PlayerPanel::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	mPanel->SetSize(newSize);
}

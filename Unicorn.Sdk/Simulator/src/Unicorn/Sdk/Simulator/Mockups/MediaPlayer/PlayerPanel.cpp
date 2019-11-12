#include "PlayerPanel.hpp"

#include "PlaylistTable.hpp"

#include "Unicorn/Xr/Reference/Metric.hpp"

#include "Unicorn/Xr/Sources/AdapterSource.hpp"
#include "Unicorn/Xr/Sources/PropertySource.hpp"
#include "Unicorn/Xr/Sources/SubpropertySource.hpp"

#include "Unicorn/Xr/Widgets/Expandable.hpp"
#include "Unicorn/Xr/Widgets/Features/Label.hpp"
#include "Unicorn/Xr/Widgets/Features/ProcedureButton.hpp"
#include "Unicorn/Xr/Widgets/Features/ScalarSlider.hpp"
#include "Unicorn/Xr/Widgets/Features/TextField.hpp"
#include "Unicorn/Xr/Widgets/Features/TextLineField.hpp"
#include "Unicorn/Xr/Widgets/Features/ToggleButton.hpp"

using namespace std;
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

	utf8 GetPlayButtonText(bool isPlaying)
	{
		return isPlaying ? "\u23F8"s : "\u23F5"s;
		//return isPlaying ? "\u23F8"s : "\u25B6"s;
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
	mPanel(AddChildUnowned(make_unique<LinearContainer>()))
{
	// TODO: Switch to unique_ptr where possible.
	
	mPanel->SetAllowUserArrangement(false);
	mPanel->SetSpecifiedGravity(LinearGravitySpec::Center);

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
		make_shared<Expandable>
		(
			"Playlist",
			[artistS, titleS]()
			{
				auto currentTrackPanel =
					make_shared<LinearContainer>(DirectionSpec::NextLine);

				auto artistF = make_shared<Label>("Artist Field", artistS);
				currentTrackPanel->AddWidget(artistF);

				auto titleF = make_shared<Label>("Title Field", titleS);
				currentTrackPanel->AddWidget(titleF);

				return currentTrackPanel;
			},
			[playerS, playlistS]()
			{
				auto playlistTable = make_shared<PlaylistTable>(playerS);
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
		);
	mPanel->AddWidget(expandablePlaylistTable);

	auto lengthS =
		MakeSubpropertySource
		(
			currentTrackS, &Track::GetLength, nullptr, nullptr,
			[playlistS](auto &&trackItr) { return IsTrackIteratorValid(playlistS, trackItr); }
		);

	auto seekC = make_shared<LinearContainer>("Seeking Panel");
	seekC->SetAllowUserArrangement(false);
	seekC->SetSpecifiedDirection(DirectionSpec::Next);
	seekC->SetSpecifiedStyle
	(
		StyleBlock
		{
			BoxingStyleSpec
			(
				Styling::BoxThickness({ 0*cm, 0*cm }, { 0.5*cm, 0.5*cm }, { 0*cm, 0*cm }), BoxThicknessSpec::Unspecified
			)
		}
	);
	mPanel->AddWidget(seekC);

	auto timeS = MakeSubpropertySource(playerS, &Player::GetCurrentTrackTime, &Player::SetCurrentTrackTime, &Player::AddCurrentTrackTimeChangedHandler);
	auto timeF = make_shared<Label>("Time Field", AdaptToString(timeS));
	seekC->AddWidget(timeF, Layout::Alignment::CenterStartBack);

	auto timeSliderF = make_shared<ScalarSlider>("Seekbar");
	timeSliderF->SetMinimum(0.0);
	timeSliderF->SetMaximumSource(lengthS);
	timeSliderF->SetSource(timeS);
	timeSliderF->SetSpecifiedDirection(DirectionSpec::Next);
	seekC->AddWidget(timeSliderF, Layout::Alignment::CenterBack, LinearContainer::AlongSizeMode::Max);

	auto lengthF = make_shared<Label>("Length Field", AdaptToString(lengthS));
	seekC->AddWidget(lengthF, Layout::Alignment::CenterEndBack);

	auto controlsC = make_shared<LinearContainer>("Controls Panel");
	controlsC->SetAllowUserArrangement(false);
	controlsC->SetSpecifiedDirection(DirectionSpec::Next);
	controlsC->SetSpecifiedGravity(LinearGravitySpec::Start);
	mPanel->AddWidget(controlsC);

	auto playingS = MakeSubpropertySource(playerS, &Player::GetIsPlaying, &Player::SetIsPlaying, &Player::AddIsPlayingChangedHandler);
	auto playPauseL =
		make_shared<Label>
		(
			"Play/Pause Label",
			make_shared<AdapterSource<utf8>>
			(
				static_pointer_cast<Source<bool>>(playingS),
				&GetPlayButtonText,
				nullptr
			)
		);

	auto playPauseButton = make_shared<ToggleButton>("Play/Pause Button", playingS);
	playPauseButton->SetFaceWidget(playPauseL);
	playPauseButton->SetSpecifiedStyle(StyleTag::Accent);
	controlsC->AddWidget(playPauseButton);

	auto stopL = make_shared<Label>("Stop Label", "\u23F9");

	auto stopButton =
		make_shared<ProcedureButton>
		(
			"Stop Button",
			[playingS, timeS]()
			{
				playingS->SetValue(false);
				timeS->SetValue(0.0);
			}
		);

	stopButton->SetFaceWidget(stopL);
	controlsC->AddWidget(stopButton);
}

void PlayerPanel::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	mPanel->SetSize(newSize);
}

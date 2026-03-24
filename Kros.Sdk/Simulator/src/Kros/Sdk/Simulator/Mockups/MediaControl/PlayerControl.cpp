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

#include "PlayerControl.hpp"

#include <Kros/XrUi/Sources/FallbackedSource.hpp>
#include <Kros/XrUi/Sources/SubpropertySource.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>
#include <Kros/XrUi/Widgets/Features/ScalarSlider.hpp>
#include <Kros/XrUi/Widgets/Features/ProcedureButton.hpp>
#include <Kros/XrUi/Widgets/Features/ToggleButton.hpp>

#include "TrackSource.hpp"

using namespace std;
using namespace std::chrono;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Mockups::MediaControl;

namespace
{
	utf8 FromTimeToString(duration<double> time)
	{
		int minutes = time.count() / 60;
		int seconds = fmod(time.count(), 60);

		return
			((minutes < 10) ? ("0" + to_string(minutes)) : to_string(minutes)) +
			":" +
			((seconds < 10) ? ("0" + to_string(seconds)) : to_string(seconds));
	}

	shared_ptr<Source<utf8>> AdaptToString(shared_ptr<Source<duration<double>>> source)
	{
		return
			make_shared<AdapterSource<utf8>>
			(
				source,
				&FromTimeToString,
				nullptr
			);
	}

	shared_ptr<Source<double>> AdaptToReal(shared_ptr<Source<duration<double>>> source)
	{
		return
			make_shared<AdapterSource<double>>
			(
				source,
				&duration<double>::count,
				[](double x) { return duration<double>(x); }
			);
	}

	utf8 GetPlayButtonText(bool isPlaying)
	{
		return isPlaying ? "\u23F8"s : "\u23F5"s;
		//return isPlaying ? "\u23F8"s : "\u25B6"s;
	}

	template <typename T, typename U>
	shared_ptr<Source<T>> MakeFallbackSource(shared_ptr<Source<T>> mainSource, U &&fallbackValue)
	{
		return make_shared<FallbackedSource<T>>(move(mainSource), forward<U>(fallbackValue));
	}
}

PlayerControl::PlayerControl() :
	PlayerControl(nullptr)
{
}

PlayerControl::PlayerControl(shared_ptr<Source<shared_ptr<Player>>> source) :
	WrapperFeature("Player Control", move(source))
{
	// TODO: Switch to unique_ptr where possible.
	
	mInnerWidget->SetAllowUserArrangement(false);
	mInnerWidget->SetSpecifiedGravity(LinearGravitySpec::Center);

	shared_ptr<Source<shared_ptr<Player>>> playerS =
		shared_ptr<Source<shared_ptr<Player>>>(GetWrapperSource(), [](auto &&) {});

	auto playlistS =
		MakeSubpropertySource(playerS, &Player::GetPlaylist, &Player::SetPlaylist, &Player::AddPlaylistChangedHandler);

	shared_ptr<Source<Playlist::const_iterator>> currentTrackIterS =
		MakeSubpropertySource(playerS, &Player::GetCurrentTrackIterator, &Player::SetCurrentTrackIterator, &Player::AddCurrentTrackChangedHandler);

	shared_ptr<Source<const Track *>> currentTrackS =
		make_shared<TrackSource>(playlistS, currentTrackIterS);

	auto lengthS = MakeSubpropertySource(currentTrackS, &Track::GetLength, nullptr, nullptr);

	auto seekC = make_shared<LinearContainer>("Seeking Panel");
	seekC->SetSpecifiedDirection(DirectionSpec::Next);
	/*
	seekC->SetSpecifiedStyle
	(
		StyleBlock
		{
			BoxingStyleSpec
			(
				BoxThickness({ 0*cm, 0*cm }, { 0.5*cm, 0.5*cm }, { 0*cm, 0*cm }), BoxThicknessSpec::Unspecified
			)
		}
	);
	*/
	mInnerWidget->AddWidget(seekC);

	auto timeS = MakeSubpropertySource(playerS, &Player::GetCurrentTrackTime, &Player::SetCurrentTrackTime, &Player::AddCurrentTrackTimeChangedHandler);
	auto timeF = make_shared<Label>("Time Field", MakeFallbackSource(AdaptToString(timeS), "-:--"));
	seekC->AddWidget(timeF, Layout::Alignment::CenterStartBack);

	auto timeSliderF = make_shared<ScalarSlider>("Seekbar");
	timeSliderF->SetMinimum(0.0);
	timeSliderF->SetMaximumSource(AdaptToReal(lengthS));
	timeSliderF->SetSource(AdaptToReal(timeS));
	timeSliderF->SetSpecifiedDirection(DirectionSpec::Next);
	timeSliderF->SetSpecifiedStyle({ LayoutStyleSpec { LogicalSizeSpec { SizeLengthContainerRatio(1), SizeLengthSpec::Auto } } });
	seekC->AddWidget(timeSliderF, Layout::Alignment::CenterBack);

	auto lengthF = make_shared<Label>("Length Field", MakeFallbackSource(AdaptToString(lengthS), "-:--"));
	seekC->AddWidget(lengthF, Layout::Alignment::CenterEndBack);

	auto controlsC = make_shared<LinearContainer>("Controls Panel");
	controlsC->SetAllowUserArrangement(false);
	controlsC->SetSpecifiedDirection(DirectionSpec::Next);
	controlsC->SetSpecifiedGravity(LinearGravitySpec::Start);
	mInnerWidget->AddWidget(controlsC);

	auto playingS = MakeSubpropertySource(playerS, &Player::GetIsPlaying, &Player::SetIsPlaying, &Player::AddIsPlayingChangedHandler);
	auto playPauseL =
		make_shared<Label>
		(
			"Play/Pause Label",
			make_shared<AdapterSource<utf8>>
			(
				MakeFallbackSource<bool>(playingS, false),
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
			MakeSubpropertySource
			(
				playerS,
				[](const auto &player) { return function<void()>(bind(&Player::Stop, player)); }, nullptr, nullptr
			)
		);

	stopButton->SetFaceWidget(stopL);
	controlsC->AddWidget(stopButton);
}

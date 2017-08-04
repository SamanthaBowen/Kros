#include "MusicPlayerPanel.hpp"

#include "Unicorn/Xr/Flow/ContentDirection.hpp"

#include "Unicorn/Xr/Widgets/Features/Label.hpp"
#include "Unicorn/Xr/Widgets/Features/ProcedureButton.hpp"
#include "Unicorn/Xr/Widgets/Features/SliderBar.hpp"
#include "Unicorn/Xr/Widgets/Features/TextField.hpp"
#include "Unicorn/Xr/Widgets/Features/TextLineField.hpp"
#include "Unicorn/Xr/Widgets/Features/ToggleButton.hpp"

#include "Unicorn/Xr/Widgets/Features/Sources/AdapterSource.hpp"
#include "Unicorn/Xr/Widgets/Features/Sources/PropertySource.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Widgets::Features::Sources;
using namespace Unicorn::Xr::Tests;

static utf8 FromTimeToString(double time)
{
	int minutes = time / 60;
	int seconds = fmod(time, 60);

	return
		((minutes < 10) ? ("0" + to_string(minutes)) : to_string(minutes)) +
		":" +
		((seconds < 10) ? ("0" + to_string(seconds)) : to_string(seconds));
}

static utf8 GetPlayButtonText(bool isPlaying)
{
	return isPlaying ? "||"s : ">"s;
}

static shared_ptr<AdapterSource<utf8>> AdaptToString(shared_ptr<Source<double>> source)
{
	return
		make_shared<AdapterSource<utf8>>
		(
			source,
			&FromTimeToString,
			nullptr
		);
}

MusicPlayerPanel::MusicPlayerPanel() :
	LinearPanel("Music Player Panel")
{
	auto artistS = make_shared<StorageSource<utf8>>("S.S.H.");
	auto trackS = make_shared<StorageSource<utf8>>("Fighting of the Spirit");
	auto timeS = make_shared<StorageSource<double>>(45);
	auto lengthS = make_shared<StorageSource<double>>(4*60 + 10);
	auto playingS = make_shared<StorageSource<bool>>();

	SetAllowUserArrangement(false);
	SetGravity(ContentLinearPosition::Center);

	auto artistF = yield_shared(new Label("Artist Field", artistS));
	AddWidget(artistF);

	auto trackF = yield_shared(new Label("Track Field", trackS));
	AddWidget(trackF);

	auto seekC = yield_shared(new LinearPanel("Seeking Panel"));
	seekC->SetAllowUserArrangement(false);
	seekC->SetDirection(ContentDirection::Next);
	AddWidget(seekC);

	auto timeF = yield_shared(new Label("Time Field", AdaptToString(timeS)));
	seekC->AddWidget(timeF, ContentAlignment::CenterStart);

	auto timeSliderF = yield_shared(new SliderBar("Seekbar"));
	timeSliderF->SetMinimum(0.0);
	timeSliderF->SetMaximumSource(lengthS);
	timeSliderF->SetSource(timeS);
	timeSliderF->SetDirection(ContentDirection::Next);
	seekC->AddWidget(timeSliderF, ContentAlignment::Center, true);

	auto lengthF = yield_shared(new Label("Length Field", AdaptToString(lengthS)));
	seekC->AddWidget(lengthF, ContentAlignment::CenterEnd);

	auto controlsC = yield_shared(new LinearPanel("Controls Panel"));
	controlsC->SetAllowUserArrangement(false);
	controlsC->SetDirection(ContentDirection::Next);
	controlsC->SetGravity(ContentLinearPosition::Start);
	AddWidget(controlsC);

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

	auto stopL = yield_shared(new Label("Stop Label", "[]"));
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

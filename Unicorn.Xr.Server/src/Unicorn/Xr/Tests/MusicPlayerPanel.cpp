#include "MusicPlayerPanel.hpp"

#include "Unicorn/Xr/Flow/ContentDirection.hpp"

#include "Unicorn/Xr/Widgets/Features/Label.hpp"
#include "Unicorn/Xr/Widgets/Features/ProcedureButton.hpp"
#include "Unicorn/Xr/Widgets/Features/SliderBar.hpp"
#include "Unicorn/Xr/Widgets/Features/TextField.hpp"
#include "Unicorn/Xr/Widgets/Features/TextLineField.hpp"
#include "Unicorn/Xr/Widgets/Features/ToggleButton.hpp"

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

static shared_ptr<PropertySource<utf8>> AdaptToString(shared_ptr<Source<double>> source)
{
	return
		make_shared<PropertySource<utf8>>
		(
			[source]()
			{
				return FromTimeToString(source->GetValue());
			},
			nullptr,
			[source](auto &&handler)
			{
				return
					source->AddValueChangedHandler
					(
						[handler](auto &&o, auto &&n)
						{
							handler
							(
								FromTimeToString(*o),
								FromTimeToString(*n)
							);
						}
					);
			}
		);
}

MusicPlayerPanel::MusicPlayerPanel() :
	LinearPanel("Music Player Panel")
{
	auto timeS = make_shared<StorageSource<double>>(5);
	auto lengthS = make_shared<StorageSource<double>>(2*60 + 4);
	auto playingS = make_shared<StorageSource<bool>>();

	SetAllowUserArrangement(false);
	SetGravity(ContentLinearPosition::Center);

	auto seekC = yield_shared(new LinearPanel("Seeking Panel"));
	seekC->SetIsAutoSizedArea(true);
	seekC->SetAllowUserArrangement(false);
	seekC->SetDirection(ContentDirection::Next);
	AddWidget(seekC, true);

	auto timeF = yield_shared(new Label("Time Field", AdaptToString(timeS)));
	timeF->SetIsAutoSizedArea(true);
	seekC->AddWidget(timeF, ContentAlignment::CenterStart, false);

	auto timeSliderF = yield_shared(new SliderBar("Seekbar"));
	timeSliderF->SetMinimum(0.0);
	timeSliderF->SetMaximumSource(lengthS);
	timeSliderF->SetSource(timeS);
	timeSliderF->SetIsAutoSizedArea(true);
	timeSliderF->SetDirection(ContentDirection::Next);
	seekC->AddWidget(timeSliderF, ContentAlignment::Center, true);

	auto lengthF = yield_shared(new Label("Length Field", AdaptToString(lengthS)));
	lengthF->SetIsAutoSizedArea(true);
	seekC->AddWidget(lengthF, ContentAlignment::CenterEnd, false);

	auto controlsC = yield_shared(new LinearPanel("Controls Panel"));
	controlsC->SetIsAutoSizedArea(true);
	controlsC->SetAllowUserArrangement(false);
	controlsC->SetDirection(ContentDirection::Next);
	controlsC->SetGravity(ContentLinearPosition::Start);
	AddWidget(controlsC, true);

	auto playPauseL =
		yield_shared
		(
			new Label
			(
				"Play/Pause Label",
				make_shared<PropertySource<utf8>>
				(
					[playingS]()
					{
						return GetPlayButtonText(playingS->GetValue());
					},
					nullptr,
					[playingS](auto &&handler)
					{
						return
							playingS->AddValueChangedHandler
							(
								[handler](auto &&o, auto &&n)
								{
									handler
									(
										GetPlayButtonText(*o),
										GetPlayButtonText(*n)
									);
								}
							);
					}
				)
			)
		);

	playPauseL->SetAlignment(ContentAlignment::CenterBack);
	playPauseL->SetIsAutoSizedArea(true);
	auto playPauseButton = yield_shared(new ToggleButton("Play/Pause Button", playingS));
	playPauseButton->SetFaceWidget(playPauseL);
	playPauseButton->SetIsAutoSizedArea(true);
	controlsC->AddWidget(playPauseButton, false);

	auto stopL = yield_shared(new Label("Stop Label", "[]"));
	stopL->SetAlignment(ContentAlignment::CenterBack);
	stopL->SetIsAutoSizedArea(true);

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
	stopButton->SetIsAutoSizedArea(true);
	controlsC->AddWidget(stopButton, false);
}

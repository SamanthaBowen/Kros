#define BOOST_BIND_NO_PLACEHOLDERS

#include "Playground.hpp"

#include <cmath>
#include <string>

#include <Unicorn/Utils/Text/utf.hpp>

#include "EmailPanel.hpp"
#include "FpsSign.hpp"
#include "PoseSign.hpp"
#include "TestEntity.hpp"
#include "WelcomeSign.hpp"

#include "MediaPlayer/PlaylistTable.hpp"
#include "MediaPlayer/PlayerPanel.hpp"

#include "Unicorn/Xr/Flow/ContentDirection.hpp"

#include "Unicorn/Xr/Input/VirtualKeyboard.hpp"
#include "Unicorn/Xr/Input/TestKeyboardBehavior.hpp"

#include "Unicorn/Xr/Reference/HumanScale.hpp"
#include "Unicorn/Xr/Reference/HumanDummy.hpp"

#include "Unicorn/Xr/Sources/AdapterSource.hpp"
#include "Unicorn/Xr/Sources/PropertySource.hpp"
#include "Unicorn/Xr/Sources/FramePolledPropertySource.hpp"
#include "Unicorn/Xr/Sources/UntieSource.hpp"

#include "Unicorn/Xr/Widgets/ButtonBase.hpp"
#include "Unicorn/Xr/Widgets/Expandable.hpp"
#include "Unicorn/Xr/Widgets/TextCaret.hpp"
#include "Unicorn/Xr/Widgets/TestWidget.hpp"

#include "Unicorn/Xr/Widgets/Containers/FreeformSpace.hpp"
#include "Unicorn/Xr/Widgets/Containers/LinearSpace.hpp"
#include "Unicorn/Xr/Widgets/Containers/GridSpace.hpp"
#include "Unicorn/Xr/Widgets/Containers/FreeformPanel.hpp"
#include "Unicorn/Xr/Widgets/Containers/LinearPanel.hpp"
#include "Unicorn/Xr/Widgets/Containers/GridPanel.hpp"

#include "Unicorn/Xr/Widgets/Features/Label.hpp"
#include "Unicorn/Xr/Widgets/Features/PictureView.hpp"
#include "Unicorn/Xr/Widgets/Features/ProcedureButton.hpp"
#include "Unicorn/Xr/Widgets/Features/RangeSlider.hpp"
#include "Unicorn/Xr/Widgets/Features/ScalarSlider.hpp"
#include "Unicorn/Xr/Widgets/Features/Table.hpp"
#include "Unicorn/Xr/Widgets/Features/TextField.hpp"
#include "Unicorn/Xr/Widgets/Features/TextLineField.hpp"
#include "Unicorn/Xr/Widgets/Features/ToggleButton.hpp"

#include "Unicorn/Xr/Viewers/SimulatorViewer.hpp"
#include "Unicorn/Xr/Viewers/OpenvrSimulatorViewer.hpp"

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
using namespace Unicorn::Xr::Graphics;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Tests;
using namespace Unicorn::Xr::Viewers;

Playground::Playground(shared_ptr<Viewer> viewer) :
	Entity("Playground")
{
	auto testEntity = yield_shared(new TestEntity());
	testEntity->SetPose(Pose(0, 8, 0));
	AddChild(testEntity);

	auto superspace = yield_shared(new FreeformSpace());
	superspace->SetSize({numeric_limits<double>::infinity(), numeric_limits<double>::infinity(), numeric_limits<double>::infinity()});
	superspace->SetAllowUserArrangement(true);

	AddChild(superspace);

	//auto welcomeSign = yield_shared(new WelcomeSign());
	//superspace->AddWidget(welcomeSign);
	//welcomeSign->SetPose(0.0, 0.0, -0.75);

	/*
	auto keyboard = yield_shared(new VirtualKeyboard());
	superspace->AddWidget(keyboard);
	keyboard->SetPose(0.0, 0.0, -0.75);

	if (auto viewerS = dynamic_pointer_cast<SimulatorViewer>(viewer))
	{
		viewerS->mXrTextController =
			make_shared<TextController>(keyboard, make_shared<TestKeyboardBehavior>());
	}
	else if (auto viewerOvr = dynamic_pointer_cast<OpenvrSimulatorViewer>(viewer))
	{
		viewerOvr->mXrTextController =
			make_shared<TextController>(keyboard, make_shared<TestKeyboardBehavior>());
	}
	*/

	auto rangeS = make_shared<StorageSource<pair<double, double>>>(pair<double, double>{0, 1});
	auto sliderTest = yield_shared(new LinearPanel(ContentDirection::Next));
	superspace->AddWidget(sliderTest);
	sliderTest->SetPose(0.0, 0.0, -0.75);
	sliderTest->AddWidget
	(
		yield_shared
		(
			new Label
			(
				"x0",
				make_shared<AdapterSource<utf8>>
				(
					static_pointer_cast<Source<double>>(make_shared<UntieSource<pair<double, double>, 0>>(rangeS)),
					[](auto &&obj) { return std::to_string(obj); },
					nullptr
				)
			)
		)
	);
	sliderTest->AddWidget(yield_shared(new RangeSlider(rangeS)));
	//sliderTest->AddWidget(yield_shared(new ScalarSlider()));
	sliderTest->AddWidget
	(
		yield_shared
		(
			new Label
			(
				"x1",
				make_shared<AdapterSource<utf8>>
				(
					static_pointer_cast<Source<double>>(make_shared<UntieSource<pair<double, double>, 1>>(rangeS)),
					[](auto &&obj) { return std::to_string(obj); },
					nullptr
				)
			)
		)
	);

	shared_ptr<MediaPlayer::Player> player = make_shared<MediaPlayer::Player>();
	shared_ptr<MediaPlayer::Playlist> playlist = make_shared<MediaPlayer::Playlist>();

	playlist->insert
	(
		playlist->end(),
		{
			MediaPlayer::Track { "Judgement Day", "DragonForce", "Reaching into Infinity", 6*60 + 13 },
			MediaPlayer::Track { "Fighting of the Spirit", "S.S.H.", "BLAST FROM THE PAST", 4*60 + 10 }
		}
	);

	player->SetPlaylist(playlist);

	auto mediaPlayerPanel = yield_shared(new MediaPlayer::PlayerPanel());
	superspace->AddWidget(mediaPlayerPanel);
	mediaPlayerPanel->SetPose({{0.4, 0.3, -0.5}}, roty_quat(-acos(0.0)*(0.75)));
	mediaPlayerPanel->SetValue(player);

	/*
	auto pictureView =
		yield_shared
		(
			new PictureView
			(
				"Picture",
				"/home/sam/Unicorn/Test-ImageView.png"
			)
		);
	superspace->AddWidget(pictureView);
	pictureView->SetPose(0.0, 0.0, -1.0);
	pictureView->SetSize(0.10, 0.10, 0.10);
	*/

	/*auto expandable =
		yield_shared
		(
			new Expandable<utf8>
			(
				"Expandable",
				[](auto &&s) { return yield_shared(new Label("l", s)); },
				[](auto &&s) { return yield_shared(new TextField("t", s)); }
			)
		);
	superspace->AddWidget(expandable);
	expandable->SetPose(0.0, 0.0, -1.0);
	expandable->SetSize(0.40, 0.40, 0.10);*/

	auto poseSign = yield_shared(new PoseSign());
	superspace->AddWidget(poseSign);
	poseSign->SetPose({{-0.4, 0, -0.5}}, roty_quat(acos(0.0)*(0.75)));

	auto fpsSign = yield_shared(new FpsSign(viewer));
	superspace->AddWidget(fpsSign);
	fpsSign->SetPose({{0.0, 0.25, -0.7}}, rotx_quat(acos(0.0)/2));

	auto emailPanel = yield_shared(new EmailPanel());
	superspace->AddWidget(emailPanel);
	emailPanel->SetPose({{0.4, 0, -0.5}}, roty_quat(-acos(0.0)*(0.75)));
}

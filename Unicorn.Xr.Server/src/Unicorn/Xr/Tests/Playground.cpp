#define BOOST_BIND_NO_PLACEHOLDERS

#include "Playground.hpp"

#include <cmath>
#include <string>

#include <Unicorn/Utils/Text/utf.hpp>
#include <Unicorn/Aux/Geolocation/Wgs.hpp>

#include "BookPanel.hpp"
#include "EmailPanel.hpp"
#include "FpsSign.hpp"
#include "GeolocationSign.hpp"
#include "PoseSign.hpp"
#include "TestEntity.hpp"
#include "WelcomeSign.hpp"

#include "MediaPlayer/PlaylistTable.hpp"
#include "MediaPlayer/PlayerPanel.hpp"

#include "Navigator/Compass.hpp"

#include "Unicorn/Xr/Flow/ContentDirection.hpp"

#include "Unicorn/Xr/Geolocation/Earth.hpp"

#include "Unicorn/Xr/Input/VirtualKeyboard.hpp"
#include "Unicorn/Xr/Input/TestKeyboardBehavior.hpp"

#include "Unicorn/Xr/Reference/HumanScale.hpp"
#include "Unicorn/Xr/Reference/HumanDummy.hpp"
#include "Unicorn/Xr/Reference/Metric.hpp"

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
#include "Unicorn/Xr/Widgets/Containers/BookContainer.hpp"
#include "Unicorn/Xr/Widgets/Containers/ScrollableSpace.hpp"
#include "Unicorn/Xr/Widgets/Containers/ScrollablePanel.hpp"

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
using namespace boost::units;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::ObservableContainers;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Geolocation;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geolocation;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Graphics;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Tests;
using namespace Unicorn::Xr::Viewers;

Playground::Playground(shared_ptr<Earth> earth, shared_ptr<Viewer> viewer) :
	Entity("Playground")
{
	constexpr auto inf = numeric_limits<double>::infinity();

	auto testEntity = yield_shared(new TestEntity(15));
	testEntity->SetPose(Pose(0*m, 8*m, 0*m));
	AddChild(testEntity);

	auto superspace = yield_shared(new FreeformSpace());
	superspace->SetSize(inf*m, inf*m, inf*m);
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

	utf8 text =
		"0123456789ABCDEF" "\n"
		"1              E" "\n"
		"2 +----------+ D" "\n"
		"3 | MUSIC 07 | C" "\n"
		"4 | -------- | B" "\n"
		"5 | 0 Do 000 | A" "\n"
		"6 | 1 Re 001 | 9" "\n"
		"7 | 2 Me 010 | 8" "\n"
		"8 | 3 Fa 011 | 7" "\n"
		"9 | 4 So 100 | 6" "\n"
		"A | 5 La 101 | 5" "\n"
		"B | 6 Te 110 | 4" "\n"
		"C | 7 Xx 111 | 3" "\n"
		"D +----------+ 2" "\n"
		"E              1" "\n"
		"FEDCBA9876543210";

	auto scrollableContainer = yield_shared(new ScrollableSpace());
	scrollableContainer->SetSecondaryScrollBarVisibility(ScrollableSpace::ScrollBarVisibility::Always);
	//scrollableContainer->SetTertiaryScrollBarVisibility(ScrollableSpace::ScrollBarVisibility::Never);
	superspace->AddWidget(scrollableContainer, FreeformSpace::SizeMode::Manual);
	scrollableContainer->SetPose(Pose(0.0*m, 0.0*m, -0.75*m));
	scrollableContainer->SetSize(0.15*m, 0.1*m, 0.1*m);

	auto textStack = yield_shared(new LinearSpace(ContentDirection::Back));
	textStack->AddWidget(yield_shared(new Label("l0", text)));
	textStack->AddWidget(yield_shared(new Label("l1", text)));
	textStack->AddWidget(yield_shared(new Label("l2", text)));
	textStack->AddWidget(yield_shared(new Label("l3", text)));
	textStack->AddWidget(yield_shared(new Label("l4", text)));
	textStack->AddWidget(yield_shared(new Label("l5", text)));
	textStack->AddWidget(yield_shared(new Label("l6", text)));
	textStack->AddWidget(yield_shared(new Label("l7", text)));
	scrollableContainer->SetWidget(textStack);
	//scrollableContainer->SetWidget(yield_shared(new Label("l", "Hello world!")));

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
	mediaPlayerPanel->SetPose({ 0.4*m, 0.3*m, -0.5*m }, roty_quat(-acos(0.0)*(0.75)));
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

	shared_ptr<Widget> poseSign;

	if (auto viewerS = dynamic_pointer_cast<OpenvrSimulatorViewer>(viewer))
		poseSign = yield_shared(new GeolocationSign(viewerS->GetGeolocationMeasurer()));
	else if (auto viewerS = dynamic_pointer_cast<SimulatorViewer>(viewer))
		poseSign = yield_shared(new GeolocationSign(viewerS->GetGeolocationMeasurer()));
	else
		poseSign = yield_shared(new PoseSign());

	superspace->AddWidget(poseSign);
	poseSign->SetPose({ -0.4*m, 0*m, -0.5*m }, roty_quat(acos(0.0)*(0.75)));

	const auto compass = superspace->AddWidget(yield_shared(new Navigator::Compass(earth)));
	compass->SetPose({ -0.4*m, 20*cm, -0.5*m }, roty_quat(acos(0.0)*(0.75)));

	auto fpsSign = yield_shared(new FpsSign(viewer));
	superspace->AddWidget(fpsSign);
	fpsSign->SetPose({ 0.0*m, 0.25*m, -0.7*m }, rotx_quat(acos(0.0)/2));

	auto emailPanel = yield_shared(new EmailPanel());
	superspace->AddWidget(emailPanel);
	emailPanel->SetPose({ 0.4*m, 0*m, -0.5*m }, roty_quat(-acos(0.0)*(0.75)));
}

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

#include "Unicorn/Xr/Reference/HumanScale.hpp"
#include "Unicorn/Xr/Reference/HumanDummy.hpp"

#include "Unicorn/Xr/Sources/AdapterSource.hpp"
#include "Unicorn/Xr/Sources/PropertySource.hpp"
#include "Unicorn/Xr/Sources/FramePolledPropertySource.hpp"

#include "Unicorn/Xr/Viewers/SimulatorViewer.hpp"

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
#include "Unicorn/Xr/Widgets/Features/SliderBar.hpp"
#include "Unicorn/Xr/Widgets/Features/Table.hpp"
#include "Unicorn/Xr/Widgets/Features/TextField.hpp"
#include "Unicorn/Xr/Widgets/Features/TextLineField.hpp"
#include "Unicorn/Xr/Widgets/Features/ToggleButton.hpp"

#include "Unicorn/Xr/Input/VirtualKeyboard.hpp"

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
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Tests;
using namespace Unicorn::Xr::Viewers;

using namespace Unicorn::Xr::Input;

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

	/*
	auto welcomeSign = yield_shared(new WelcomeSign());
	superspace->AddWidget(welcomeSign);
	welcomeSign->SetPose(0.0, 0.0, -1.0);
	*/

	auto keyboard = yield_shared(new VirtualKeyboard());
	superspace->AddWidget(keyboard);
	keyboard->SetPose(0.0, 0.0, -1.0);

	/*auto keyTest = yield_shared(new LinearPanel());
	superspace->AddWidget(keyTest);
	keyTest->SetPose(0.0, 0.0, -1.0);
	//keyTest->SetSize(0.40, 0.40, 0.10);
	keyTest->AddWidget(yield_shared(new Key("X", nullopt, nullopt, nullopt)));
	keyTest->AddWidget(yield_shared(new Key("5", "%", nullopt, nullopt)));
	keyTest->AddWidget(yield_shared(new Key("4", "$", "€", nullopt)));
	keyTest->AddWidget(yield_shared(new Key("a", "A", "\u03B1", "\u05D0")));*/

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
	mediaPlayerPanel->SetPose({{0.60, 0.4, -0.8}}, roty_quat(-acos(0.0)*(0.75)));
	//mediaPlayerPanel->SetSize({{0.40, 0.15, 0.07}});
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
	poseSign->SetPose({{-0.55, 0, -0.74}}, roty_quat(acos(0.0)*(0.75)));

	auto fpsSign = yield_shared(new FpsSign(viewer));
	superspace->AddWidget(fpsSign);
	fpsSign->SetPose({{0.0, 0.3, -0.85}}, rotx_quat(acos(0.0)/2));

	auto emailPanel = yield_shared(new EmailPanel());
	superspace->AddWidget(emailPanel);
	emailPanel->SetPose({{0.60, 0, -0.8}}, roty_quat(-acos(0.0)*(0.75)));
	//emailPanel->SetSize({{0.40, 0.45, 0.07}});

	auto testWidget = yield_shared(new TestWidget());
	superspace->AddWidget(testWidget);
	testWidget->SetPose(0.0, 0.0, 0.75);
}

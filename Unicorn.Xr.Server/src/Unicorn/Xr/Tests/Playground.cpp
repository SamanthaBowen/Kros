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
#include "Unicorn/Xr/Widgets/TextCaret.hpp"
#include "Unicorn/Xr/Widgets/TestWidget.hpp"

#include "Unicorn/Xr/Widgets/Containers/FreeformSpace.hpp"
#include "Unicorn/Xr/Widgets/Containers/LinearSpace.hpp"
#include "Unicorn/Xr/Widgets/Containers/GridSpace.hpp"
#include "Unicorn/Xr/Widgets/Containers/FreeformPanel.hpp"
#include "Unicorn/Xr/Widgets/Containers/LinearPanel.hpp"
#include "Unicorn/Xr/Widgets/Containers/GridPanel.hpp"

#include "Unicorn/Xr/Widgets/Features/Expandable.hpp"
#include "Unicorn/Xr/Widgets/Features/Label.hpp"
#include "Unicorn/Xr/Widgets/Features/PictureView.hpp"
#include "Unicorn/Xr/Widgets/Features/ProcedureButton.hpp"
#include "Unicorn/Xr/Widgets/Features/SliderBar.hpp"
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
using namespace Unicorn::Xr::Graphics;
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

	/*
	auto welcomeSign = yield_shared(new WelcomeSign());
	superspace->AddWidget(welcomeSign);
	welcomeSign->SetPose(0.0, 0.0, -1.0);
	*/

	/*
	auto container = yield_shared(new GridPanel());
	superspace->AddWidget(container);
	container->SetPose(0.0, 0.0, -1.0);
	container->SetSize(0.40, 0.40, 0.10);
	container->AddWidget(yield_shared(new Label("l000", "0")), {0,0,0});
	container->AddWidget(yield_shared(new Label("l001", "1")), {1,0,0});
	container->AddWidget(yield_shared(new Label("l002", "2")), {2,0,0});
	container->AddWidget(yield_shared(new Label("l010", "3")), {0,1,0});
	container->AddWidget(yield_shared(new Label("l011", "4")), {1,1,0});
	container->AddWidget(yield_shared(new Label("l012", "5")), {2,1,0});
	container->AddWidget(yield_shared(new Label("l020", "6")), {0,2,0});
	container->AddWidget(yield_shared(new Label("l021", "7")), {1,2,0});
	container->AddWidget(yield_shared(new Label("l022", "8")), {2,2,0});
	container->AddWidget(yield_shared(new Label("l100", "9")), {0,0,1});
	container->AddWidget(yield_shared(new Label("l101", "A")), {1,0,1});
	container->AddWidget(yield_shared(new Label("l102", "B")), {2,0,1});
	container->AddWidget(yield_shared(new Label("l110", "C")), {0,1,1});
	container->AddWidget(yield_shared(new Label("l111", "D")), {1,1,1});
	container->AddWidget(yield_shared(new Label("l112", "E")), {2,1,1});
	container->AddWidget(yield_shared(new Label("l120", "F")), {0,2,1});
	container->AddWidget(yield_shared(new Label("l121", "G")), {1,2,1});
	container->AddWidget(yield_shared(new Label("l122", "H")), {2,2,1});
	container->AddWidget(yield_shared(new Label("l200", "I")), {0,0,2});
	container->AddWidget(yield_shared(new Label("l201", "J")), {1,0,2});
	container->AddWidget(yield_shared(new Label("l202", "K")), {2,0,2});
	container->AddWidget(yield_shared(new Label("l210", "L")), {0,1,2});
	container->AddWidget(yield_shared(new Label("l211", "M")), {1,1,2});
	container->AddWidget(yield_shared(new Label("l212", "N")), {2,1,2});
	container->AddWidget(yield_shared(new Label("l220", "O")), {0,2,2});
	container->AddWidget(yield_shared(new Label("l221", "P")), {1,2,2});
	container->AddWidget(yield_shared(new Label("l222", "Q")), {2,2,2});
	*/

	auto fakeTrack = MediaPlayer::Track { "Allying of the Body", "VNC", "trickle from the future", 59*60 + 59 };

	shared_ptr<MediaPlayer::Player> player = make_shared<MediaPlayer::Player>();
	shared_ptr<MediaPlayer::Playlist> playlist = make_shared<MediaPlayer::Playlist>();

	playlist->insert
	(
		playlist->end(),
		{
			fakeTrack,
			MediaPlayer::Track { "Judgement Day", "DragonForce", "Reaching into Infinity", 6*60 + 13 }
		}
	);

	auto playlistTable = yield_shared(new MediaPlayer::PlaylistTable(player));
	superspace->AddWidget(playlistTable);
	playlistTable->SetPose(0.0, 0.0, -1.0);
	playlistTable->SetValue(playlist);
	playlist->push_back(MediaPlayer::Track { "Fighting of the Spirit", "S.S.H.", "BLAST FROM THE PAST", 4*60 + 10 });
	playlist->erase(playlist->begin());

	auto mediaPlayerPanel = yield_shared(new MediaPlayer::PlayerPanel());
	superspace->AddWidget(mediaPlayerPanel);
	mediaPlayerPanel->SetPose({{0.60, 0.4, -0.8}}, roty_quat(-acos(0.0)*(0.75)));
	mediaPlayerPanel->SetSize({{0.40, 0.15, 0.07}});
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
	emailPanel->SetSize({{0.40, 0.45, 0.07}});

	auto testWidget = yield_shared(new TestWidget());
	superspace->AddWidget(testWidget);
	testWidget->SetPose(0.0, 0.0, 0.75);
}

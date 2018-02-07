#define BOOST_BIND_NO_PLACEHOLDERS

#include <Unicorn/Utils/Text/utf.hpp>
#include "Playground.hpp"

#include <cmath>
#include <string>

#include "EmailPanel.hpp"
#include "FpsSign.hpp"
#include "MusicPlayerPanel.hpp"
#include "PoseSign.hpp"
#include "TestEntity.hpp"
#include "WelcomeSign.hpp"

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

#include "Unicorn/Xr/Widgets/Features/Label.hpp"
#include "Unicorn/Xr/Widgets/Features/ProcedureButton.hpp"
#include "Unicorn/Xr/Widgets/Features/SliderBar.hpp"
#include "Unicorn/Xr/Widgets/Features/TextField.hpp"
#include "Unicorn/Xr/Widgets/Features/TextLineField.hpp"
#include "Unicorn/Xr/Widgets/Features/ToggleButton.hpp"
#include "Unicorn/Xr/Widgets/Features/PictureView.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::qvm;

using namespace Unicorn::Utils;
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

	auto container = yield_shared(new GridSpace());
	superspace->AddWidget(container);
	container->AddWidget(yield_shared(new Label("l000", "0")), {0,0,0});
	container->AddWidget(yield_shared(new Label("l001", "1")), {1,0,0});
	container->AddWidget(yield_shared(new Label("l002", "2")), {2,0,0});
	container->AddWidget(yield_shared(new Label("l010", "3")), {0,1,0});
	container->AddWidget(yield_shared(new Label("l011", "4")), {1,1,0});
	container->AddWidget(yield_shared(new Label("l012", "5")), {2,1,0});
	container->AddWidget(yield_shared(new Label("l020", "6")), {0,2,0});
	container->AddWidget(yield_shared(new Label("l021", "7")), {1,2,0});
	container->AddWidget(yield_shared(new Label("l022", "8")), {2,2,0});
	container->AddWidget(yield_shared(new Label("l100", "_")), {0,0,1});
	container->AddWidget(yield_shared(new Label("l101", "_")), {1,0,1});
	container->AddWidget(yield_shared(new Label("l102", "_")), {2,0,1});
	container->AddWidget(yield_shared(new Label("l110", "_")), {0,1,1});
	container->AddWidget(yield_shared(new Label("l111", "_")), {1,1,1});
	container->AddWidget(yield_shared(new Label("l112", "_")), {2,1,1});
	container->AddWidget(yield_shared(new Label("l120", "_")), {0,2,1});
	container->AddWidget(yield_shared(new Label("l121", "_")), {1,2,1});
	container->AddWidget(yield_shared(new Label("l122", "_")), {2,2,1});

	for (auto &widget : container->GetWidgets())
		widget->SetIsAutoSized(true);

	container->SetGravity(ContentAlignment::Center);
	container->SetAllowUserArrangement(false);

	container->SetPose(0.0, 0.0, -1.0);
	container->SetSize(0.40, 0.40, 0.10);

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

	auto musicPlayerPanel = yield_shared(new MusicPlayerPanel());
	superspace->AddWidget(musicPlayerPanel);
	musicPlayerPanel->SetPose({{0.60, 0.4, -0.8}}, roty_quat(-acos(0.0)*(0.75)));
	musicPlayerPanel->SetSize({{0.40, 0.15, 0.07}});

	auto testWidget = yield_shared(new TestWidget());
	superspace->AddWidget(testWidget);
	testWidget->SetPose(0.0, 0.0, 0.75);
}

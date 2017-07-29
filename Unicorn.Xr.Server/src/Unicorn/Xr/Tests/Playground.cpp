#include <Unicorn/Utils/Text/utf.hpp>
#include "Playground.hpp"

#include <cmath>
#include <string>

#include "TestEntity.hpp"

#include "Unicorn/Xr/Flow/ContentDirection.hpp"

#include "Unicorn/Xr/Reference/HumanScale.hpp"
#include "Unicorn/Xr/Reference/HumanDummy.hpp"

#include "Unicorn/Xr/Viewers/SimulatorViewer.hpp"

#include "Unicorn/Xr/Widgets/ButtonBase.hpp"
#include "Unicorn/Xr/Widgets/TextCaret.hpp"
#include "Unicorn/Xr/Widgets/TestWidget.hpp"

#include "Unicorn/Xr/Widgets/Containers/FreeformSpace.hpp"
#include "Unicorn/Xr/Widgets/Containers/LinearSpace.hpp"
#include "Unicorn/Xr/Widgets/Containers/FreeformPanel.hpp"
#include "Unicorn/Xr/Widgets/Containers/LinearPanel.hpp"

#include "Unicorn/Xr/Widgets/Features/Label.hpp"
#include "Unicorn/Xr/Widgets/Features/ProcedureButton.hpp"
#include "Unicorn/Xr/Widgets/Features/SliderBar.hpp"
#include "Unicorn/Xr/Widgets/Features/TextField.hpp"
#include "Unicorn/Xr/Widgets/Features/TextLineField.hpp"

#include "Unicorn/Xr/Widgets/Features/Sources/PropertySource.hpp"
#include "Unicorn/Xr/Widgets/Features/Sources/FramePolledPropertySource.hpp"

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
using namespace Unicorn::Xr::Viewers;

Playground::Playground(shared_ptr<SimulatorViewer> viewer) :
	Entity("Playground")
{
	auto testEntity = yield_shared(new TestEntity());
	testEntity->SetPose(Pose(0, 8, 0));
	AddChild(testEntity);

	auto superspace = yield_shared(new FreeformSpace());
	superspace->SetSize({{numeric_limits<double>::infinity(), numeric_limits<double>::infinity(), numeric_limits<double>::infinity()}});
	superspace->SetAllowUserArrangement(true);

	AddChild(superspace);

	auto label =
		yield_shared
		(
			new TextField
			(
				u8"Demo Explain Label",
				u8"The colored cube attached to your normal cursor is a 3D cursor that" u8"\n"
				u8"can simulate VR gestures." u8"\n"
				u8"\n"
				u8"      Hold Right Shift + Mouse Move: Rotate Self" u8"\n"
				u8"                       Num Pad ↑←↓→: Move Self" u8"\n"
				u8"Hold Left Mouse Button + Mouse Move: Grab and Drag Highlighted Box" u8"\n"
				u8"                 Right Mouse Button: Place/Remove Second" u8"\n"
				u8"                                     Stationary Grab" u8"\n"
				u8"                Middle Mouse Button: Enable/Disable Pushing" u8"\n"
				u8"                                     with 3D Cursor" u8"\n"
				u8"                 Mouse Scroll Wheel: Move 3D Cursor    " u8"\n"
				u8"                                     Forwards/Backwards" u8"\n"
				u8"                               ↑←↓→: Move Caret" u8"\n"
				u8"                           Ctrl + P: Place Human Dummy at" u8"\n"
				u8"                                     Current Location"
			)
		);
	superspace->AddWidget(label);
	label->SetPose(0.0, 0.0, -1.0);
	label->SetSize({{1.25, 0.75, 0.05}});
	label->SetAlignment(ContentAlignment::TextStart);

	shared_ptr<Label> poseLabel = yield_shared(new Label("Test Pose Label"));
	poseLabel->SetSource
	(
		make_shared<PropertySource<utf8>>
		(
			[poseLabel]() -> utf8
			{
				auto pose = poseLabel->GetAbsolutePose();

				return to_string(pose);
			},
			nullptr,
			[poseLabel](auto &&fn) -> boost::signals2::connection
			{
				return poseLabel->AddAbsolutePoseChangedHandler([fn](auto &&o, auto &&n) { fn(to_string(o), to_string(n)); });
			}
		)
	);
	superspace->AddWidget(poseLabel);
	poseLabel->SetPose({{-1.1, 0, -0.57}}, roty_quat(acos(0.0)/2));
	poseLabel->SetSize({{1, 0.25, 0.05}});
	poseLabel->SetAlignment
	(
		ContentAlignment
		(
			ContentAlignmentMode::HorizontalLogical,
			{{
				ContentLinearPosition::Center,
				ContentLinearPosition::Center,
				ContentLinearPosition::End
			}}
		)
	);

	auto fpsLabelSpace = yield_shared(new FreeformSpace());
	superspace->AddWidget(fpsLabelSpace);
	fpsLabelSpace->SetPose({{0.0, 0.6, -0.85}}, rotx_quat(acos(0.0)/2));
	fpsLabelSpace->SetSize({{1, 0.25, 0.05}});
	fpsLabelSpace->SetAllowUserArrangement(false);

	shared_ptr<Label> fpsLabel = yield_shared(new Label("FPS Label"));
	fpsLabel->SetSource
	(
		make_shared<FramePolledPropertySource<utf8>>
		(
			[viewer]() -> utf8
			{
				//return "FPS: " + std::to_string(viewer->GetAverageFps());

				double fps = viewer->GetAverageFps();
				int fakeRandom = int(fps * 8);

				if (fakeRandom % 4 == 0)
					return "FPS: " + std::to_string(viewer->GetAverageFps()) + "";
				else if (fakeRandom % 4 == 1)
					return "FPS: " + std::to_string(viewer->GetAverageFps()) + ".";
				else if (fakeRandom % 4 == 2)
					return "FPS: " + std::to_string(viewer->GetAverageFps()) + "..";
				else// if (fakeRandom % 4 == 3)
					return "FPS: " + std::to_string(viewer->GetAverageFps()) + "...";

				/*
				if (const auto caret = viewer->GetCaret())
				{
					const auto selection = caret->GetAttachedSelection();

					if (selection)
						return selection->GetSelected();
					else
						return "<nothing selected>";
				}
				else
					return "<no caret>";
				*/
			},
			nullptr
		)
	);
	fpsLabelSpace->AddWidget(fpsLabel);
	//fpsLabel->SetPose({{0.0, 0.6, -0.85}}, rotx_quat(acos(0.0)/2));
	fpsLabel->SetPose({{0.0, 0.0, 0.0}});
	fpsLabel->SetSize({{1, 0.25, 0.05}});
	fpsLabel->SetAlignment
	(
		ContentAlignment
		(
			ContentAlignmentMode::HorizontalLogical,
			{{
				ContentLinearPosition::Start,
				ContentLinearPosition::Center,
				ContentLinearPosition::End
			}}
		)
	);

	static int sCounter = 0;

	auto testButton =
		yield_shared
		(
			new ProcedureButton
			(
				"Test Button",
				[fpsLabel]()
				{
					fpsLabel->SetSource(make_shared<StorageSource<utf8>>());
					fpsLabel->SetValue(u8"Button pressed " + std::to_string(++sCounter) + u8" times!");
				}
			)
		);
	fpsLabelSpace->AddWidget(testButton);
	testButton->SetPose({{0.3, 0, 0}});

	auto testSpace = yield_shared(new LinearPanel());
	superspace->AddWidget(testSpace);
	testSpace->SetPose({{1.2, 0, -0.9}}, roty_quat(-acos(0.0)/2));
	testSpace->SetSize({{0.75, 0.75, 0.75}});
	testSpace->SetAllowUserArrangement(false);
	testSpace->SetGravity(ContentLinearPosition::Start);

	auto toL = yield_shared(new Label("To Label", "To"));
	toL->SetIsAutoSizedArea(true);
	testSpace->AddWidget(toL, ContentAlignment::TextStart, false);
	auto toF = yield_shared(new TextLineField("To Field", "dev@example.com"));
	toF->SetAlignment(ContentAlignment::TextStart);
	toF->SetIsAutoSizedArea(true);
	testSpace->AddWidget(toF, true);

	auto ccL = yield_shared(new Label("Cc Label", "Cc"));
	ccL->SetIsAutoSizedArea(true);
	testSpace->AddWidget(ccL, ContentAlignment::TextStart, false);
	auto ccF = yield_shared(new TextLineField("Cc Field", ""));
	ccF->SetAlignment(ContentAlignment::TextStart);
	ccF->SetIsAutoSizedArea(true);
	testSpace->AddWidget(ccF, true);

	auto bccL = yield_shared(new Label("Bcc Label", "Bcc"));
	bccL->SetIsAutoSizedArea(true);
	testSpace->AddWidget(bccL, ContentAlignment::TextStart, false);
	auto bccF = yield_shared(new TextLineField("Bcc Field", ""));
	bccF->SetAlignment(ContentAlignment::TextStart);
	bccF->SetIsAutoSizedArea(true);
	testSpace->AddWidget(bccF, true);

	auto fromL = yield_shared(new Label("From Label", "From"));
	fromL->SetIsAutoSizedArea(true);
	testSpace->AddWidget(fromL, ContentAlignment::TextStart, false);
	auto fromF = yield_shared(new TextLineField("From Field", ""));
	fromF->SetAlignment(ContentAlignment::TextStart);
	fromF->SetIsAutoSizedArea(true);
	testSpace->AddWidget(fromF, true);

	auto subjectL = yield_shared(new Label("Subject Label", "Subject"));
	subjectL->SetIsAutoSizedArea(true);
	testSpace->AddWidget(subjectL, ContentAlignment::TextStart, false);
	auto subjectF = yield_shared(new TextLineField("Subject Field", "Unicorn Media Published!"));
	subjectF->SetAlignment(ContentAlignment::TextStart);
	subjectF->SetIsAutoSizedArea(true);
	testSpace->AddWidget(subjectF, true);

	auto contentL = yield_shared(new Label("Content Label", "Content"));
	contentL->SetIsAutoSizedArea(true);
	testSpace->AddWidget(contentL, ContentAlignment::TextStart, false);
	auto contentF = yield_shared(new TextField("Content Field", ""));
	contentF->SetAlignment(ContentAlignment::TextStart);
	contentF->SetIsAutoSizedArea(false);
	testSpace->AddWidget(contentF, true);

	auto sendL = yield_shared(new Label("Send Label", "Send"));
	sendL->SetAlignment(ContentAlignment::CenterBack);
	sendL->SetIsAutoSizedArea(true);
	auto sendButton = yield_shared(new ProcedureButton("Send Button", [](){}));
	sendButton->SetFaceWidget(sendL);
	sendButton->SetIsAutoSizedArea(true);
	testSpace->AddWidget(sendButton, true);

	auto sliderBar = yield_shared(new SliderBar());
	sliderBar->SetDirection(ContentDirection::PreviousLine);
	superspace->AddWidget(sliderBar);
}

#include "Utils/Text/unicode.hpp"

#include "../TestEntity.hpp"

#include "../Reference/HumanScale.hpp"
#include "../Reference/HumanDummy.hpp"

#include "../Widgets/Features/Sources/PropertySource.hpp"

#include "../Widgets/TestWidget.hpp"
#include "../Widgets/Containers/Space.hpp"
#include "../Widgets/Features/Label.hpp"

#include "Playground.hpp"

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Widgets::Features::Sources;
using namespace Unicorn::Xr::Tests;
using namespace Unicorn::Xr::Reference;

Playground::Playground() :
	Entity("Playground")
{
	auto testEntity = yield_shared(new TestEntity());
	testEntity->SetPose(Pose(0, 8, 0));
	AddChild(testEntity);

	auto dummy = yield_shared(new HumanDummy());

	dummy->SetPose
	(
		Pose
		(
			0,
			-(Human::Height::cMean - Human::Head::Length::cRoughAvg/2)/2,
			Human::Head::Length::cRoughAvg
		)
	);
	AddChild(dummy);

	auto superspace = yield_shared(new Space());
	superspace->SetPose(Pose(0, 0, -0.70));
	superspace->SetSize({{numeric_limits<double>::infinity(), numeric_limits<double>::infinity(), numeric_limits<double>::infinity()}});
	superspace->SetAllowUserArrangement(true);

	AddChild(superspace);

	// TODO: Setting position of Widget should move Compartment, not Inner Widget.

	auto label =
		yield_shared
		(
			new Label
			(
				"Demo Explain Label",
				"Move yourself around the world by holding down Shift and using WASD.\n"
				"The colored cube attached to your cursor is a 3D cursor that can simulate VR gestures.\n"
				"Use the scroll wheel to move the 3D cursor towards/away from you.\n"
				"Hold the mouse's left button to grab and drag the big or small boxes around."
			)
		);
	label->SetSize({{1, 0.5, 0.05}});
	label->SetAlignment
	(
		ContentAlignment
		(
			ContentAlignmentMode::HorizontalLogical,
			{{
				ContentAlignment::LinearPosition::Start,
				ContentAlignment::LinearPosition::Center,
				ContentAlignment::LinearPosition::End
			}}
		)
	);
	superspace->AddWidget(label);

	shared_ptr<Label> poseLabel = yield_shared(new Label("Test Pose Label"));
	poseLabel->SetSource
	(
		static_pointer_cast<Source<utf8>>
		(
			make_shared<PropertySource<utf8>>
			(
				[&label]() -> utf8
				{
					auto pose = label->GetAbsolutePose();

					return to_string(pose);
				},
				nullptr,
				[poseLabel](auto &&fn) -> boost::signals2::connection
				{
					return poseLabel->AddAbsolutePoseChangedHandler([fn](auto &&o, auto &&n) { fn(to_string(o), to_string(n)); });
				}
			)
		)
	);
	poseLabel->SetSize({{1, 0.25, 0.05}});
	poseLabel->SetAlignment
	(
		ContentAlignment
		(
			ContentAlignmentMode::HorizontalLogical,
			{{
				ContentAlignment::LinearPosition::Center,
				ContentAlignment::LinearPosition::Center,
				ContentAlignment::LinearPosition::Center
			}}
		)
	);
	superspace->AddWidget(poseLabel);

	auto space0 = yield_shared(new Space());
	space0->SetSize({{0.5, 0.5, 0.5}});
	space0->SetAllowUserArrangement(true);
	superspace->AddWidget(space0);

	space0->AddWidget(yield_shared(new TestWidget()));
	space0->AddWidget(yield_shared(new TestWidget()));
	space0->AddWidget(yield_shared(new TestWidget()));
	space0->AddWidget(yield_shared(new TestWidget()));

	space0->AddWidget(yield_shared(new TestWidget()));
	space0->AddWidget(yield_shared(new TestWidget()));
	space0->AddWidget(yield_shared(new TestWidget()));
	space0->AddWidget(yield_shared(new TestWidget()));

	auto space1 = yield_shared(new Space());
	space1->SetSize({{0.5, 0.5, 0.5}});
	space1->SetAllowUserArrangement(true);
	superspace->AddWidget(space1);

	space1->AddWidget(yield_shared(new TestWidget()));
	space1->AddWidget(yield_shared(new TestWidget()));
	space1->AddWidget(yield_shared(new TestWidget()));
	space1->AddWidget(yield_shared(new TestWidget()));

	space1->AddWidget(yield_shared(new TestWidget()));
	space1->AddWidget(yield_shared(new TestWidget()));
	space1->AddWidget(yield_shared(new TestWidget()));
	space1->AddWidget(yield_shared(new TestWidget()));
}

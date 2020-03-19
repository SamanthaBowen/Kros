#include "Station.hpp"

#include <Unicorn/Utils/Math/Constants.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

#include "ActivityWindow.hpp"

#include <Unicorn/Aux/Graphics/Colors/Rgb.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include <Unicorn/Xr/Widgets/Containers/ScrollableContainer.hpp>
#include "EmailPanel.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::Containers;

using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Viewers;

using namespace Unicorn::Utils::Math;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Widgets::Features;

namespace
{
	constexpr Color FromRgb(Rgb<float> relative)
	{
		return
			{
				relative.R,
				relative.G,
				relative.B
			};
	}

	constexpr auto DogerBlue		= FromRgb(Rgb<uint8_t>(0x1E, 0x90, 0xFF));
	constexpr auto Tomato			= FromRgb(Rgb<uint8_t>(0xFF, 0x63, 0x47));
}

Station::Station(SimulatorViewer *viewer) :
	Entity("Station"),
	mActivityWindowsContainer(AddChildUnowned(make_unique<LinearContainer>("Activity Windows Container", DirectionSpec::Next))),
	mMiscWindowsContainer(AddChildUnowned(make_unique<FreeformContainer>("Misc Windows Container"))),
	mActivityManagementWindow(mMiscWindowsContainer->AddWidgetUnowned(make_unique<ActivityManagementWindow>())),
	mStatusWindow(mMiscWindowsContainer->AddWidgetUnowned(make_unique<StatusWindow>(viewer)))
{
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	mActivityWindowsContainer->SetAllowUserArrangement(true);
	mActivityWindowsContainer->SetPose(0*m, 0*m, 0*m);
	mMiscWindowsContainer->SetSize(infLength, infLength, infLength);
	mActivityManagementWindow->SetPose({ -0.4*m, 0*m, 0*m }, roty_quat(quarter_tau*(0.75)));
	mStatusWindow->SetPose({ 0.4*m, 0*m, 0*m }, roty_quat(-quarter_tau*(0.75)));

	{
		utf8 text =
			"# Welcome to Unicorn SDK Simulator #" "\n"
			"" "\n"
			"## Credits ##" "\n"
			"" "\n"
			"The Milky Way panorama" "\n"
			"  ESO/S. Brunier" "\n"
			"" "\n"
			"# Interesting Unimportant Text #" "\n"
			"" "\n"
			"    This text is very unimportant but" "\n"
			"interesting. It's so interesting, in " "\n"
			"fact, that you should pretend that   " "\n"
			"it's very important. So important,   " "\n"
			"that you would take the time to read " "\n"
			"it when you should be doing thing    " "\n"
			"that are actually important.         " "\n"
			"    I briefly considered using a     " "\n"
			"Lorem Ipsum generator. But actual    " "\n"
			"English text gives a better idea of  " "\n"
			"how things will be displayed, but I  " "\n"
			"think you've got the idea at this    " "\n"
			"point.                               " "\n"
			"" "\n"
			"    \"In publishing and graphic       " "\n"
			"design, lorem ipsum is a placeholder " "\n"
			"text used to demonstrate the visual  " "\n"
			"form of a document without relying on" "\n"
			"meaningful content (also called      " "\n"
			"greeking).\" - Wikipedia              " "\n"
			"    This text is very unimportant but" "\n"
			"interesting. It's so interesting, in " "\n"
			"fact, that you should pretend that   " "\n"
			"it's very important. So important,   " "\n"
			"that you would take the time to read " "\n"
			"it when you should be doing thing    " "\n"
			"that are actually important.         ";

		auto scrollableContainer = make_unique<ScrollableContainer>();
		scrollableContainer->SetSecondaryScrollBarVisibility(ScrollableContainer::ScrollBarVisibility::Always);
		//scrollableContainer->SetTertiaryScrollBarVisibility(ScrollableContainer::ScrollBarVisibility::Never);

		//auto textStack = make_shared<LinearContainer>(DirectionSpec::Back);
		/*
		textStack->AddWidget(make_shared<Label>("l0", text));
		textStack->AddWidget(make_shared<Label>("l1", text));
		textStack->AddWidget(make_shared<Label>("l2", text));
		textStack->AddWidget(make_shared<Label>("l3", text));
		textStack->AddWidget(make_shared<Label>("l4", text));
		textStack->AddWidget(make_shared<Label>("l5", text));
		textStack->AddWidget(make_shared<Label>("l6", text));
		textStack->AddWidget(make_shared<Label>("l7", text));
		scrollableContainer->SetWidget(textStack);
		*/

		{
			auto label = make_unique<Label>("l", move(text));
			label->SetAlignment(Xr::Layout::Alignment::TextStartCenter);
			
			scrollableContainer->SetWidget(move(label));
		}

		auto welcomeActivity = make_unique<Activity>("Welcome", DogerBlue, ActivityIntent({ "Welcome" }), move(scrollableContainer));
		auto welcomeWindow = make_unique<ActivityWindow>(move(welcomeActivity));
		mActivityManagementWindow->AddActivityWindow(welcomeWindow.get());
		mActivityWindowsContainer->AddWidget(move(welcomeWindow));

		auto emailActivity = make_unique<Activity>("New Email Draft", Tomato, ActivityIntent({ "New", "Email Draft" }), make_unique<EmailPanel>());
		auto emailWindow = make_unique<ActivityWindow>(move(emailActivity));
		mActivityManagementWindow->AddActivityWindow(emailWindow.get());
		mActivityWindowsContainer->AddWidget(move(emailWindow));
	}
}

Station::~Station()
{
}

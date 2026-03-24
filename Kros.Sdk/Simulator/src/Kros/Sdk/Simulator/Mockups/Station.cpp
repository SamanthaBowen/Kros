/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#define BOOST_BIND_NO_PLACEHOLDERS

#include "Station.hpp"

#include <algorithm>
#include <Kros/Utils/Math/Constants.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>

#include "ActivityWindow.hpp"

#include <Kros/Aux/Graphics/Colors/Rgb.hpp>
#include <Kros/XrUi/Input/BasicTextInputMethod.hpp>
#include <Kros/XrUi/Input/TestKeyboardBehavior.hpp>
#include <Kros/XrUi/Widgets/TestWidget.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>
#include <Kros/XrUi/Widgets/Containers/ScrollableContainer.hpp>

#include "Kros/Sdk/Simulator/Viewers/SimulatorViewer.hpp"
#include "EmailPanel.hpp"
#include "Activities/DefaultActivity.hpp"
#include "Activities/EmailActivity.hpp"
#include "Activities/LaunchMenuActivity.hpp"
#include "Activities/MediaPlayerActivity.hpp"
#include "Activities/PictureViewerActivity.hpp"
#include "Activities/VoxelDrawingActivity.hpp"
#include "Activities/VrGameActivity.hpp"
#include "Activities/WelcomeActivity.hpp"
#include "Activities/TestActivity.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;

using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Activities;
using namespace Kros::Sdk::Simulator::Viewers;

using namespace Kros::Utils::Math;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Widgets::Features;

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

	constexpr auto DodgerBlue		= FromRgb(Rgb<uint8_t>(0x1E, 0x90, 0xFF));
	constexpr auto Tomato			= FromRgb(Rgb<uint8_t>(0xFF, 0x63, 0x47));
}

Station::Station(SimulatorViewer *viewer) :
	Entity("Station"),
	mViewer(viewer),
	mActivityWindowsContainer(AddChildUnowned(make_unique<LinearContainer>("Activity Windows Container", DirectionSpec::Next))),
	mMiscWidgetsContainer(AddChildUnowned(make_unique<FreeformContainer>("Misc Widgets Container"))),
	mActivityManagementWindow(mMiscWidgetsContainer->AddWidgetUnowned(make_unique<ActivityManagementWindow>(this))),
	mStatusWindow(mMiscWidgetsContainer->AddWidgetUnowned(make_unique<StatusWindow>(mViewer))),
	mRlMarkersContainer(AddChildUnowned(make_unique<FreeformContainer>("RL Markers Container"))),
	mKeyboard(make_shared<VirtualKeyboard>())
{
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	mActivityWindowsContainer->SetAllowUserArrangement(true);
	mActivityWindowsContainer->AddSizeChangedHandler(bind(&Station::HandleActivityWindowsContainerSizeChanged, this, _2));
	HandleActivityWindowsContainerSizeChanged(mActivityWindowsContainer->GetSize());
	mMiscWidgetsContainer->SetAllowUserArrangement(true);
	mMiscWidgetsContainer->SetSpecifiedSize(infLength, infLength, infLength);

	mActivityManagementWindow->SetPose({ -30*cm, 0*m, 30*cm }, roty_quat(quarter_tau*(0.75)));
	mActivityManagementWindow->SetTitleIsVisible(true);

	mStatusWindow->SetPose({ 40*cm, 0*m, 30*cm }, roty_quat(-quarter_tau*(0.75)));

	if (mViewer)
	{
		mViewer->AddTextInputMethod
		(
			make_shared<BasicTextInputMethod>(mKeyboard, make_shared<TestKeyboardBehavior>())
		);
	}

	mRlMarkersContainer->SetAllowUserArrangement(false);
	mRlMarkersContainer->SetSpecifiedSize(infLength, infLength, infLength);

	//CreateActivityWindow(ActivityIntent({ "Welcome" }));
	CreateActivityWindow(ActivityIntent({ "Launch Menu" }));
	//CreateActivityWindow(ActivityIntent({ "New", "VR Game" }));
	//CreateActivityWindow(ActivityIntent({ "New", "Email Draft" }));
}

Station::~Station()
{
}

SimulatorViewer *Station::GetViewer()
{
	return mViewer;
}

ActivityWindow *Station::CreateActivityWindow()
{
	return CreateActivityWindow(ActivityIntent({ "Launch Menu" }));
}

ActivityWindow *Station::CreateActivityWindow(ActivityIntent intent)
{
	if (auto activity = AcquireActivity(move(intent)))
	{
		auto windowUp = make_unique<ActivityWindow>(this, move(activity));
		auto window = windowUp.get();

		mActivityWindows.emplace(window, move(windowUp));
		mActivityManagementWindow->AddActivityWindow(window);
		mActivityWindowsContainer->AddWidget(window);

		return window;
	}
	else
		return nullptr;
}

unique_ptr<RlMarker> Station::CreateRlMarker(shared_ptr<RlPoint> point)
{
	unique_ptr<RlMarker> marker(new RlMarker(this, move(point)));

	mRlMarkersContainer->AddWidgetUnowned(marker);
	marker->UpdatePose();

	return marker;
}

void Station::ShowActivityWindow(ActivityWindow *window)
{
	mActivityWindowsContainer->AddWidget(window);
}

void Station::HideActivityWindow(ActivityWindow *window)
{
	mActivityWindowsContainer->RemoveWidget(window);
}

void Station::CloseActivityWindow(ActivityWindow *window)
{
	mActivityManagementWindow->RemoveActivityWindow(window);
	HideActivityWindow(window);
	mActivityWindows.erase(window);
}

namespace
{
	bool PathMatches(vector<utf8>::const_iterator begin, vector<utf8>::const_iterator end)
	{
		return (begin == end);
	}

	template <typename... SegmentsRemaining>
	bool PathMatches(vector<utf8>::const_iterator begin, vector<utf8>::const_iterator end, std::string_view segment0, SegmentsRemaining &&... segmentsRemaining)
	{
		if (begin != end)
		{
			if (*begin == segment0)
				return PathMatches(begin + 1, end, forward<SegmentsRemaining>(segmentsRemaining)...);
			else
				return false;
		}
		else
			return false;
	}

	template <typename... Segments>
	bool PathMatches(const vector<utf8> &path, Segments &&... segments)
	{
		return PathMatches(cbegin(path), cend(path), forward<Segments>(segments)...);
	}
}

namespace
{
	unique_ptr<Widget> CreateTestScrollableContainer()
	{
		unique_ptr<ScrollableContainer> container = make_unique<ScrollableContainer>();

		{
			unique_ptr<Label> label = make_unique<Label>();

			utf8 text =
				"  0123456789ABCDEF    0123456789ABCDEF" "\n"
				"" "\n"
				"0 0123456789ABCDEF 0  0123456789ABCDEF" "\n"
				"1 GHIJKLMNOPQRSTUV 1  GHIJKLMNOPQRSTUV" "\n"
				"2 WXYZ      abcdef 2  WXYZ .,?!\"abcdef" "\n"
				"3 ghijklmnopqrstuv 3  ghijklmnopqrstuv" "\n"
				"4 wxyz      Á   É  4  " "\n"
				"5   Í     Ó     ÚÜ 5  " "\n"
				"6           á   é  6  " "\n"
				"7              D F 7  " "\n"
				"8 GH               8  " "\n"
				"9                  9  " "\n"
				"A                  A  " "\n";

			label->SetValue(move(text));
			container->SetWidget(move(label));
		}

		return container;
	}

	unique_ptr<Widget> CreateTestWidget()
	{
		return make_unique<TestWidget>();
	}
}

unique_ptr<Activity> Station::AcquireActivity(ActivityIntent intent)
{
	const auto &path = intent.GetResource().GetPathSegments();

	if (PathMatches(path, "Launch Menu"))
		return make_unique<LaunchMenuActivity>(move(intent));
	else if (PathMatches(path, "Welcome"))
		return make_unique<WelcomeActivity>(move(intent));
	else if (PathMatches(path, "New", "Email Draft"))
		return make_unique<EmailActivity>(move(intent));
	else if (PathMatches(path, "New", "Voxel Drawing"))
		return make_unique<VoxelDrawingActivity>(move(intent));
	else if (PathMatches(path, "New", "VR Game"))
		return make_unique<VrGameActivity>(move(intent));
	else if (PathMatches(path, "Demo Playlist"))
		return make_unique<MediaPlayerActivity>(move(intent));
	else if (PathMatches(path, "Demo Picture"))
		return make_unique<PictureViewerActivity>(move(intent));
	else if (PathMatches(path, "Test", "Scrollable Container"))
		return make_unique<TestActivity>(move(intent), CreateTestWidget());
	else
		return make_unique<DefaultActivity>(move(intent));
}

void Station::SetKeyboardIsEnabled(bool isEnabled)
{
	if (!mMiscWidgetsContainer->ContainsWidget(mKeyboard.get()) and isEnabled)
	{
		mMiscWidgetsContainer->AddWidget(mKeyboard.get());
		mKeyboard->SetPose(Pose(8*cm, -27*cm, 17*cm, rotx_quat(-(1/6.0)*tau)));
	}
	else if (mMiscWidgetsContainer->ContainsWidget(mKeyboard.get()) and !isEnabled)
		mMiscWidgetsContainer->RemoveWidget(mKeyboard.get());
}

void Station::HandleActivityWindowsContainerSizeChanged(const vec<XrUi::Geometry::Length, 3> &newSize)
{
	mActivityWindowsContainer->SetPose(0*m, 0*m, Z(newSize)/2);
}

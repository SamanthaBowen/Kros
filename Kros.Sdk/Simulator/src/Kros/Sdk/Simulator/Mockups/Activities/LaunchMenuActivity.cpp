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

#include "LaunchMenuActivity.hpp"

#include <filesystem>

#include <Kros/XrUi/Reference/Colors.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>
#include <Kros/XrUi/Graphics/detail/FreeImagePicture.hpp>
#include <Kros/XrUi/Graphics/detail/OpencvPicture.hpp>
#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>
#include <Kros/XrUi/Widgets/Features/PictureView.hpp>
#include <Kros/XrUi/Widgets/Features/ProcedureButton.hpp>

#include "Kros/Sdk/Simulator/Mockups/ActivityIntent.hpp"

using namespace std;
using namespace std::filesystem;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Graphics::detail;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Activities;

class LaunchMenuActivity::LaunchMenuItem :
	public ProcedureButton
{
	public:
		LaunchMenuItem(LaunchMenuActivity *activity, ActivityIntent intent, utf8 name, path iconPath);
	private:
		ActivityIntent mIntent;
		utf8 mName;
		std::unique_ptr<PictureView> mIconView;
};

LaunchMenuActivity::LaunchMenuItem::LaunchMenuItem(LaunchMenuActivity *activity, ActivityIntent intent, utf8 name, path iconPath) :
	ProcedureButton
	(
		[activity, intent { move(intent) }]()
		{
			activity->GetWindow()->RequestActivity(intent);
		}
	),
	mIntent(move(intent)),
	mName(move(name)),
	//mIconView(make_unique<PictureView>(move(iconPath)))
	mIconView
	(
		make_unique<PictureView>
		(
			make_shared<FreeImagePicture>(iconPath.native())//, 128.0/(4*cm))
		)
	)
{
	mIconView->SetSpecifiedSize(SizeLengthContainerRatio(1), SizeLengthContainerRatio(1));

	SetFaceWidget(mIconView.get());
}

class LaunchMenuActivity::LaunchMenuCategory :
	public LinearContainer
{
	public:
		LaunchMenuCategory(utf8 name);

		void AddItem(std::unique_ptr<LaunchMenuItem> item);
	private:
		std::unique_ptr<Label> mNameLabel;
		std::unique_ptr<LinearContainer> mItemsContainer;
};

LaunchMenuActivity::LaunchMenuCategory::LaunchMenuCategory(utf8 name) :
	LinearContainer(DirectionSpec::NextLine),
	mNameLabel(AddWidgetUnowned(make_unique<Label>("Name Label", move(name)))),
	mItemsContainer(AddWidgetUnowned(make_unique<LinearContainer>(DirectionSpec::Next)))
{
}

void LaunchMenuActivity::LaunchMenuCategory::AddItem(unique_ptr<LaunchMenuItem> item)
{
	mItemsContainer->AddWidget(move(item));
}

LaunchMenuActivity::LaunchMenuActivity(ActivityIntent intent) :
	Activity("Launch Menu", DodgerBlue, move(intent)),
	//mScrollableContainer(make_unique<ScrollableContainer>()),
	//mCategoriesContainer(mScrollableContainer->SetWidgetUnowned(make_unique<FlowContainer>()))
	mCategoriesContainer(make_unique<FlowContainer>())
{
	//mScrollableContainer->SetSecondaryScrollBarVisibility(ScrollableContainer::ScrollBarVisibility::Always);

	{
		auto welcomeCategory = make_unique<LaunchMenuCategory>("Welcome");
		welcomeCategory->AddItem(make_unique<LaunchMenuItem>(this, ActivityIntent({ "Welcome" }), "Welcome", "data/icons/Material/meeting_room-black.png"));
		mCategoriesContainer->AddWidget(move(welcomeCategory));
	}

	{
		auto demoCategory = make_unique<LaunchMenuCategory>("Demo Apps");
		demoCategory->AddItem(make_unique<LaunchMenuItem>(this, ActivityIntent({ "New", "Email Draft" }), "New Email Draft", "data/icons/Material/mail-black.png"));
		demoCategory->AddItem(make_unique<LaunchMenuItem>(this, ActivityIntent({ "New", "Voxel Drawing" }), "New Voxel Drawing", "data/icons/Material/brush-black.png"));
		demoCategory->AddItem(make_unique<LaunchMenuItem>(this, ActivityIntent({ "New", "VR Game" }), "New VR Game", "data/icons/Material/sports_esports-black.png"));
		demoCategory->AddItem(make_unique<LaunchMenuItem>(this, ActivityIntent({ "Demo Picture" }), "Demo Picture", "data/icons/Material/photo_library-black.png"));
		demoCategory->AddItem(make_unique<LaunchMenuItem>(this, ActivityIntent({ "Demo Playlist" }), "Demo Playlist", "data/icons/Material/video_library-black.png"));
		//demoCategory->AddItem(make_unique<LaunchMenuItem>(this, ActivityIntent({ "Test", "Scrollable Container" }), "Test Scrollable Container", "data/icons/Material/construction-black.png"));
		mCategoriesContainer->AddWidget(move(demoCategory));
	}

	//SetWidget(mScrollableContainer.get());
	SetWidget(mCategoriesContainer.get());
}

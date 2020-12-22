#include "LaunchMenuActivity.hpp"

#include <filesystem>

#include <Unicorn/Xr/Reference/Metric.hpp>
#include <Unicorn/Xr/Graphics/detail/FreeImagePicture.hpp>
#include <Unicorn/Xr/Graphics/detail/OpencvPicture.hpp>
#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include <Unicorn/Xr/Widgets/Features/PictureView.hpp>
#include <Unicorn/Xr/Widgets/Features/ProcedureButton.hpp>

#include "Unicorn/Sdk/Simulator/Mockups/ActivityIntent.hpp"
#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace std::filesystem;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Graphics::detail;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Activities;
using namespace Unicorn::Sdk::Simulator::Reference;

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
		auto mockupsCategory = make_unique<LaunchMenuCategory>("Mockup Apps");
		mockupsCategory->AddItem(make_unique<LaunchMenuItem>(this, ActivityIntent({ "New", "Email Draft" }), "New Email Draft", "data/icons/Material/mail-black.png"));
		mockupsCategory->AddItem(make_unique<LaunchMenuItem>(this, ActivityIntent({ "New", "Voxel Drawing" }), "New Voxel Drawing", "data/icons/Material/brush-black.png"));
		mockupsCategory->AddItem(make_unique<LaunchMenuItem>(this, ActivityIntent({ "New", "VR Game" }), "New VR Game", "data/icons/Material/games-black.png"));
		mockupsCategory->AddItem(make_unique<LaunchMenuItem>(this, ActivityIntent({ "Demo Playlist" }), "Demo Playlist", "data/icons/Material/movie-black.png"));
		mCategoriesContainer->AddWidget(move(mockupsCategory));
	}

	//SetWidget(mScrollableContainer.get());
	SetWidget(mCategoriesContainer.get());
}

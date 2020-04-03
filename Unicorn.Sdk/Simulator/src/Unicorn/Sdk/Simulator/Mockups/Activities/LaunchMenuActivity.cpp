#include "LaunchMenuActivity.hpp"

#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include <Unicorn/Xr/Widgets/Features/ProcedureButton.hpp>

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Activities;
using namespace Unicorn::Sdk::Simulator::Reference;

namespace
{
	class LaunchMenuCategory :
		public LinearContainer
	{
		public:
			LaunchMenuCategory(utf8 name);

			void AddItem();
		private:
			std::unique_ptr<Label> mNameLabel;
			std::unique_ptr<LinearContainer> mItemsContainer;
	};

	LaunchMenuCategory::LaunchMenuCategory(utf8 name) :
		LinearContainer(DirectionSpec::NextLine),
		mNameLabel(AddWidgetUnowned(make_unique<Label>("Name Label", move(name)))),
		mItemsContainer(AddWidgetUnowned(make_unique<LinearContainer>(DirectionSpec::Next)))
	{
		AddItem();
		AddItem();
		AddItem();
	}

	void LaunchMenuCategory::AddItem()
	{
		mItemsContainer->AddWidget(make_unique<ProcedureButton>());
	}
}

LaunchMenuActivity::LaunchMenuActivity(ActivityIntent intent) :
	Activity("Launch Menu", DogerBlue, move(intent)),
	//mScrollableContainer(make_unique<ScrollableContainer>()),
	//mCategoriesContainer(mScrollableContainer->SetWidgetUnowned(make_unique<FlowContainer>()))
	mCategoriesContainer(make_unique<FlowContainer>())
{
	//mScrollableContainer->SetSecondaryScrollBarVisibility(ScrollableContainer::ScrollBarVisibility::Always);

	mCategoriesContainer->AddWidget(make_unique<LaunchMenuCategory>("Welcome"));
	mCategoriesContainer->AddWidget(make_unique<LaunchMenuCategory>("Mockup Apps"));

	//SetWidget(mScrollableContainer.get());
	SetWidget(mCategoriesContainer.get());
}

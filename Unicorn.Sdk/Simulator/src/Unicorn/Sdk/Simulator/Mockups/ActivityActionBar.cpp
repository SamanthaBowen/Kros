#define BOOST_BIND_NO_PLACEHOLDERS

#include "ActivityActionBar.hpp"

#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include <Unicorn/Xr/Widgets/Features/ProcedureButton.hpp>

using namespace std;
using namespace std::placeholders;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups;

ActivityActionBar::ActionCategoryInfo::ActionCategoryInfo
(
	unique_ptr<LinearContainer> menu,
	unique_ptr<PopupButton> button,
	boost::signals2::scoped_connection toggledConnection
) :
	Menu(move(menu)),
	Button(move(button)),
	ToggledConnection(move(toggledConnection))
{
}

void ActivityActionBar::ActionCategoryInfo::AddActions()
{
}

template <typename... ActionNamesRemaining>
void ActivityActionBar::ActionCategoryInfo::AddActions(utf8 actionName0, ActionNamesRemaining &&... actionNamesRemaining)
{
	auto actionButton = make_unique<ProcedureButton>();
	actionButton->SetFaceWidget(make_unique<Label>("l", move(actionName0)));
	Menu->AddWidget(move(actionButton));

	AddActions(forward<ActionNamesRemaining>(actionNamesRemaining)...);
}

ActivityActionBar::ActivityActionBar() :
	Section("Activity Action Bar"),
	mContainer(SetInnerWidgetUnowned(make_unique<LinearContainer>(DirectionSpec::Next)))
{
	AddActionCategory("File").AddActions("Save", "Save As");
	AddActionCategory("View").AddActions("Reset Zoom", "Zoom In", "Zoom Out");
	AddActionCategory("Edit").AddActions("Cut", "Copy", "Paste");
}

ActivityActionBar::ActionCategoryInfo &ActivityActionBar::AddActionCategory(utf8 name)
{
	auto popupButton = make_unique<PopupButton>();
	popupButton->SetFaceWidget(make_unique<Label>("l", move(name)));
	auto popupMenu = make_unique<LinearContainer>();
	popupButton->SetPopupWidget(popupMenu.get());

	mContainer->AddWidget(popupButton.get());

	size_t categoryIndex = mCategories.size();
	auto isToggledChangedConnection = popupButton->AddIsToggledChangedHandler(bind(&ActivityActionBar::HandleCategoryToggled, this, categoryIndex, _2));

	return
		mCategories.emplace_back
		(
			move(popupMenu),
			move(popupButton),
			move(isToggledChangedConnection)
		);
}

void ActivityActionBar::HandleCategoryToggled(size_t categoryIndex, bool newIsToggled)
{
	if (newIsToggled)
	{
		for (size_t i = 0; i < mCategories.size(); ++i)
		{
			if (i != categoryIndex)
				mCategories[i].Button->SetIsToggled(false);
		}
	}
}

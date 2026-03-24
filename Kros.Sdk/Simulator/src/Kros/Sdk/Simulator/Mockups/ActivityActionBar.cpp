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

#include "ActivityActionBar.hpp"

#include <Kros/XrUi/Widgets/Features/Label.hpp>
#include <Kros/XrUi/Widgets/Features/ProcedureButton.hpp>

#include "Kros/Sdk/Simulator/Actions/Edit.hpp"
#include "Kros/Sdk/Simulator/Actions/Misc.hpp"

using namespace std;
using namespace std::placeholders;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Input;

using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator;
using namespace Kros::Sdk::Simulator::Mockups;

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
}

bool ActivityActionBar::GetIsEmpty() const
{
	return mCategoriesByName.empty();
}

void ActivityActionBar::Add(ActionSet actionSet)
{
	bool oldIsEmpty = GetIsEmpty();

	if (actionSet == Actions::File::ActionSet)
		AddActionCategory("File", actionSet, 0);
	else if (actionSet == Actions::View::ActionSet)
		AddActionCategory("View", actionSet, 1);
	else if (actionSet == Actions::Edit::ActionSet)
		AddActionCategory("Edit", actionSet, 2);
	else if (actionSet == Actions::Connect::ActionSet)
		AddActionCategory("Connect", actionSet, 3);
	else
		AddActionCategory(actionSet.GetInfo().Name, actionSet, -1);

	if (oldIsEmpty)
		mIsEmptyChanged(false);
}

void ActivityActionBar::Clear()
{
	bool oldIsEmpty = GetIsEmpty();

	mContainer->RemoveAllWidgets();
	mCategoriesByName.clear();

	if (!oldIsEmpty)
		mIsEmptyChanged(true);
}

ActivityActionBar::ActionCategoryInfo &ActivityActionBar::AddActionCategory(utf8 name, ActionSet actions, size_t index)
{
	auto popupButton = make_unique<PopupButton>();
	popupButton->SetFaceWidget(make_unique<Label>("l", name));
	auto popupMenu = make_unique<LinearContainer>();
	popupButton->SetPopupWidget(popupMenu.get());

	if (index > mContainer->GetWidgetCount() or index < 0)
		index = mContainer->GetWidgetCount();

	mContainer->AddWidget(popupButton.get(), index);

	auto isToggledChangedConnection = popupButton->AddIsToggledChangedHandler(bind(&ActivityActionBar::HandleCategoryToggled, this, name, _2));

	auto &category =
		mCategoriesByName.emplace
		(
			piecewise_construct,
			make_tuple(move(name)),
			make_tuple
			(
				move(popupMenu),
				move(popupButton),
				move(isToggledChangedConnection)
			)
		).first->second;

	for (auto action : actions)
		category.AddActions(action.GetInfo().Name);

	return category;
}

ActivityActionBar::ActionCategoryInfo &ActivityActionBar::GetActionCategory(utf8_view name)
{
	return mCategoriesByName.at(name);
}

void ActivityActionBar::HandleCategoryToggled(utf8_view name, bool newIsToggled)
{
	if (newIsToggled)
	{
		for (auto &category : mCategoriesByName)
		{
			if (utf8_view(category.first) != name)
				category.second.Button->SetIsToggled(false);
		}
	}
}

#include "ActivityActionBar.hpp"

#include <Unicorn/Xr/Widgets/PopupButton.hpp>
#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>
#include <Unicorn/Xr/Widgets/Features/ProcedureButton.hpp>

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Mockups;

namespace
{
	void AddActions(LinearContainer &container)
	{
	}

	template <typename... ActionNamesRemaining>
	void AddActions(LinearContainer &container, utf8 actionName0, ActionNamesRemaining &&... actionNamesRemaining)
	{
		auto actionButton = make_unique<ProcedureButton>();
		actionButton->SetFaceWidget(make_unique<Label>("l", move(actionName0)));
		container.AddWidget(move(actionButton));

		AddActions(container, forward<ActionNamesRemaining>(actionNamesRemaining)...);
	}

	template <typename... ActionNames>
	void AddActionCategory(LinearContainer &container, utf8 actionCategoryName, ActionNames &&... actionNames)
	{
		auto popupButton = make_unique<PopupButton>();
		popupButton->SetFaceWidget(make_unique<Label>("l", move(actionCategoryName)));
		auto popupMenuUp = make_unique<LinearContainer>();
		const auto popupMenu = popupMenuUp.get();
		popupButton->SetPopupWidget(move(popupMenuUp));

		AddActions(*popupMenu, forward<ActionNames>(actionNames)...);

		container.AddWidget(move(popupButton));
	}
}

ActivityActionBar::ActivityActionBar() :
	Section("Activity Action Bar"),
	mContainer(SetInnerWidgetUnowned(make_unique<LinearContainer>(DirectionSpec::Next)))
{
	AddActionCategory(*mContainer, "File", "Save", "Save As");
	AddActionCategory(*mContainer, "View", "Reset Zoom", "Zoom In", "Zoom Out");
	AddActionCategory(*mContainer, "Edit", "Cut", "Copy", "Paste");
}

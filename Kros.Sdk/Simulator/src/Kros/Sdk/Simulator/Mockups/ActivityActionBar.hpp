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

#ifndef Kros_Sdk_Simulator_Mockups_ActivityActionBar_hpp
#define Kros_Sdk_Simulator_Mockups_ActivityActionBar_hpp

#include <unordered_map>

#include <Kros/Aux/Input/ActionSet.hpp>

#include <Kros/XrUi/Widgets/PopupButton.hpp>
#include <Kros/XrUi/Widgets/Section.hpp>
#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>

namespace Kros::Sdk::Simulator::Mockups
{
	//! \brief The section of the ActivityWindow where ActionSets are presented as popups.
	class ActivityActionBar :
		public XrUi::Widgets::Section
	{
		public:
			ActivityActionBar();

			bool GetIsEmpty() const;
			void Add(Aux::Input::ActionSet actionSet);
			void Clear();

			template <typename Handler>
			boost::signals2::connection AddIsEmptyChangedHandler(Handler &&handler);
		private:
			struct ActionCategoryInfo
			{
				std::unique_ptr<XrUi::Widgets::Containers::LinearContainer> Menu;
				std::unique_ptr<XrUi::Widgets::PopupButton> Button;
				boost::signals2::scoped_connection ToggledConnection;

				ActionCategoryInfo
				(
					std::unique_ptr<XrUi::Widgets::Containers::LinearContainer> menu,
					std::unique_ptr<XrUi::Widgets::PopupButton> button,
					boost::signals2::scoped_connection toggledConnection
				);

				void AddActions();

				template <typename... ActionNamesRemaining>
				void AddActions(Kros::Utils::Text::utf8 actionName0, ActionNamesRemaining &&... actionNamesRemaining);
			};

			std::unique_ptr<XrUi::Widgets::Containers::LinearContainer> mContainer;
			std::unordered_map<Utils::Text::utf8, ActionCategoryInfo> mCategoriesByName;
			boost::signals2::signal<void (bool isEmpty)> mIsEmptyChanged;

			ActionCategoryInfo &AddActionCategory(Utils::Text::utf8 name, Aux::Input::ActionSet actions, size_t index);
			ActionCategoryInfo &GetActionCategory(Utils::Text::utf8_view name);
			void HandleCategoryToggled(Utils::Text::utf8_view name, bool newIsToggled);
	};

	template <typename Handler>
	boost::signals2::connection ActivityActionBar::AddIsEmptyChangedHandler(Handler &&handler)
	{
		return mIsEmptyChanged.connect(std::forward<Handler>(handler));
	}
}

#endif

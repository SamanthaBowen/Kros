#ifndef Unicorn_Sdk_Simulator_Mockups_ActivityActionBar_hpp
#define Unicorn_Sdk_Simulator_Mockups_ActivityActionBar_hpp

#include <unordered_map>

#include <Unicorn/Aux/Input/ActionSet.hpp>

#include <Unicorn/Xr/Widgets/PopupButton.hpp>
#include <Unicorn/Xr/Widgets/Section.hpp>
#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>

namespace Unicorn::Sdk::Simulator::Mockups
{
	//! \brief The section of the ActivityWindow where ActionSets are presented as popups.
	class ActivityActionBar :
		public Xr::Widgets::Section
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
				std::unique_ptr<Xr::Widgets::Containers::LinearContainer> Menu;
				std::unique_ptr<Xr::Widgets::PopupButton> Button;
				boost::signals2::scoped_connection ToggledConnection;

				ActionCategoryInfo
				(
					std::unique_ptr<Xr::Widgets::Containers::LinearContainer> menu,
					std::unique_ptr<Xr::Widgets::PopupButton> button,
					boost::signals2::scoped_connection toggledConnection
				);

				void AddActions();

				template <typename... ActionNamesRemaining>
				void AddActions(Unicorn::Utils::Text::utf8 actionName0, ActionNamesRemaining &&... actionNamesRemaining);
			};

			std::unique_ptr<Xr::Widgets::Containers::LinearContainer> mContainer;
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

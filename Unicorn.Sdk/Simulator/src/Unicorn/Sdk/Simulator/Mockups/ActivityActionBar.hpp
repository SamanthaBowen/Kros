#ifndef Unicorn_Sdk_Simulator_Mockups_ActivityActionBar_hpp
#define Unicorn_Sdk_Simulator_Mockups_ActivityActionBar_hpp

#include <vector>

#include <Unicorn/Xr/Widgets/PopupButton.hpp>
#include <Unicorn/Xr/Widgets/Section.hpp>
#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>

namespace Unicorn::Sdk::Simulator::Mockups
{
	class ActivityActionBar :
		public Xr::Widgets::Section
	{
		public:
			ActivityActionBar();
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
			std::vector<ActionCategoryInfo> mCategories;

			ActionCategoryInfo &AddActionCategory(Utils::Text::utf8 name);
			void HandleCategoryToggled(size_t categoryIndex, bool newIsToggled);
	};
}

#endif

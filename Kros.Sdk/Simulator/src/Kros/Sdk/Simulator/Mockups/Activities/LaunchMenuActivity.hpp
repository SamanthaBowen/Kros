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

#ifndef Kros_Sdk_Simulator_Mockups_Activities_LaunchMenuActivity_hpp
#define Kros_Sdk_Simulator_Mockups_Activities_LaunchMenuActivity_hpp

#include <Kros/XrUi/Widgets/Containers/ScrollableContainer.hpp>
#include <Kros/XrUi/Widgets/Containers/FlowContainer.hpp>

#include "Kros/Sdk/Simulator/Mockups/Activity.hpp"

namespace Kros::Sdk::Simulator::Mockups::Activities
{
	//! \brief Activity for viewing the Launch Menu.
	class LaunchMenuActivity :
		public Activity
	{
		public:
			LaunchMenuActivity(ActivityIntent intent);
		private:
			class LaunchMenuItem;
			class LaunchMenuCategory;

			//std::unique_ptr<XrUi::Widgets::Containers::ScrollableContainer> mScrollableContainer;
			std::unique_ptr<XrUi::Widgets::Containers::FlowContainer> mCategoriesContainer;
	};
}

#endif

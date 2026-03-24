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

#ifndef Kros_Sdk_Simulator_Mockups_Activities_WelcomeActivity_hpp
#define Kros_Sdk_Simulator_Mockups_Activities_WelcomeActivity_hpp

#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>
#include <Kros/XrUi/Widgets/Containers/ScrollableContainer.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>
#include <Kros/XrUi/Widgets/Features/ProcedureButton.hpp>

#include "Kros/Sdk/Simulator/Mockups/Activity.hpp"

namespace Kros::Sdk::Simulator::Mockups::Activities
{
	//! \brief Activity for viewing the Welcome page.
	class WelcomeActivity :
		public Activity
	{
		public:
			WelcomeActivity(ActivityIntent intent);
		private:
			std::unique_ptr<XrUi::Widgets::Containers::ScrollableContainer> mScrollableContainer;
			std::unique_ptr<XrUi::Widgets::Containers::LinearContainer> mLinearContainer;
			std::unique_ptr<XrUi::Widgets::Features::Label> mLabel;
			std::unique_ptr<XrUi::Widgets::Features::ProcedureButton> mLaunchMenuButton;
	};
}

#endif

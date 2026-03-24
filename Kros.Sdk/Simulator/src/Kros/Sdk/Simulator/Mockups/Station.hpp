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

#ifndef Kros_Sdk_Simulator_Mockups_Station_hpp
#define Kros_Sdk_Simulator_Mockups_Station_hpp

#include <Kros/XrUi/Entity.hpp>
#include <Kros/XrUi/Input/VirtualKeyboard.hpp>
#include <Kros/XrUi/Widgets/Containers/FreeformContainer.hpp>
#include <Kros/XrUi/Widgets/Containers/LinearContainer.hpp>

#include "Activity.hpp"
#include "ActivityWindow.hpp"
#include "ActivityIntent.hpp"
#include "ActivityManagementWindow.hpp"
#include "RlMarker.hpp"
#include "StatusWindow.hpp"

namespace Kros::Sdk::Simulator::Viewers
{
	class SimulatorViewer;
}

namespace Kros::Sdk::Simulator::Mockups
{
	class RlMarker;

	//! \brief The user interface that serves a similar role as the traditional desktop's window manager.
	class Station :
		public XrUi::Entity
	{
		friend ActivityWindow;

		public:
			Station(Viewers::SimulatorViewer *viewer);
			virtual ~Station();

			Viewers::SimulatorViewer *GetViewer();

			ActivityWindow *CreateActivityWindow();
			ActivityWindow *CreateActivityWindow(ActivityIntent intent);

			std::unique_ptr<RlMarker> CreateRlMarker(std::shared_ptr<RlPoint> point);

			void SetKeyboardIsEnabled(bool isEnabled);
		private:
			Viewers::SimulatorViewer *mViewer;
			std::unordered_map<ActivityWindow *, std::unique_ptr<ActivityWindow>> mActivityWindows;

			std::unique_ptr<XrUi::Widgets::Containers::LinearContainer> mActivityWindowsContainer;

			/*
				HACK: The only way the windows will have visible panels/plane borders is if
				they are in a container so they are given a compartment.
			*/
			std::unique_ptr<XrUi::Widgets::Containers::FreeformContainer> mMiscWidgetsContainer;
			std::unique_ptr<ActivityManagementWindow> mActivityManagementWindow;
			std::unique_ptr<StatusWindow> mStatusWindow;
			std::unique_ptr<XrUi::Widgets::Containers::FreeformContainer> mRlMarkersContainer;
			std::shared_ptr<XrUi::Input::VirtualKeyboard> mKeyboard;

			void ShowActivityWindow(ActivityWindow *window);
			void HideActivityWindow(ActivityWindow *window);
			void CloseActivityWindow(ActivityWindow *window);
			std::unique_ptr<Activity> AcquireActivity(ActivityIntent intent);

			void HandleActivityWindowsContainerSizeChanged(const boost::qvm::vec<XrUi::Geometry::Length, 3> &newSize);
	};
}

#include "Kros/Sdk/Simulator/Viewers/SimulatorViewer.hpp"

#endif

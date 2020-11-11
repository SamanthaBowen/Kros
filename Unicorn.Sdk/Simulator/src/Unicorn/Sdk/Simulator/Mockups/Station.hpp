#ifndef Unicorn_Sdk_Simulator_Mockups_Station_hpp
#define Unicorn_Sdk_Simulator_Mockups_Station_hpp

#include <Unicorn/Xr/Entity.hpp>
#include <Unicorn/Xr/Input/VirtualKeyboard.hpp>
#include <Unicorn/Xr/Widgets/Containers/FreeformContainer.hpp>
#include <Unicorn/Xr/Widgets/Containers/LinearContainer.hpp>

#include "Activity.hpp"
#include "ActivityWindow.hpp"
#include "ActivityIntent.hpp"
#include "ActivityManagementWindow.hpp"
#include "RlMarker.hpp"
#include "StatusWindow.hpp"

namespace Unicorn::Sdk::Simulator::Viewers
{
	class SimulatorViewer;
}

namespace Unicorn::Sdk::Simulator::Mockups
{
	class RlMarker;

	//! \brief The user interface that serves a similar role as the traditional desktop's window manager.
	class Station :
		public Xr::Entity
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

			std::unique_ptr<Xr::Widgets::Containers::LinearContainer> mActivityWindowsContainer;

			/*
				HACK: The only way the windows will have visible panels/plane borders is if
				they are in a container so they are given a compartment.
			*/
			std::unique_ptr<Xr::Widgets::Containers::FreeformContainer> mMiscWidgetsContainer;
			std::unique_ptr<ActivityManagementWindow> mActivityManagementWindow;
			std::unique_ptr<StatusWindow> mStatusWindow;
			std::unique_ptr<Xr::Widgets::Containers::FreeformContainer> mRlMarkersContainer;
			std::shared_ptr<Xr::Input::VirtualKeyboard> mKeyboard;

			void ShowActivityWindow(ActivityWindow *window);
			void HideActivityWindow(ActivityWindow *window);
			void CloseActivityWindow(ActivityWindow *window);
			std::unique_ptr<Activity> AcquireActivity(ActivityIntent intent);

			void HandleActivityWindowsContainerSizeChanged(const boost::qvm::vec<Xr::Geometry::Length, 3> &newSize);
	};
}

#include "Unicorn/Sdk/Simulator/Viewers/SimulatorViewer.hpp"

#endif

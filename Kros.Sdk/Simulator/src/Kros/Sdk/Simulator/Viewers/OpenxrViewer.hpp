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

#ifndef Kros_Sdk_Simulator_Viewers_OpenxrViewer_hpp
#define Kros_Sdk_Simulator_Viewers_OpenxrViewer_hpp

#include <Kros/XrUi/Compositor.hpp>
#include <Kros/XrUi/SpatialAnchor.hpp>
#include <Kros/XrUi/detail/Sdl3/Sdl3Window.hpp>

#include "Kros/Sdk/Simulator/Controllers/RemoteSkeletonController.hpp"
#include "SimulatorViewer.hpp"

namespace Kros::Sdk::Simulator::Mockups::Orbiting
{
	class Orbit;
}

namespace Kros::Sdk::Simulator::Viewers
{
	class ArCameraSet;

	namespace detail
	{
		class HandGestureController;
	}

	//! \brief VR Viewer implemented using Khronos' OpenXR API.
	class OpenxrViewer :
		public SimulatorViewer
	{
		public:
			OpenxrViewer
			(
				XrUi::detail::Sdl3Window* sdl3Window,
				Ogre::RenderWindow* ogreWindow,
				XrUi::Geolocation::Earth *earth,
				std::optional<RlCameraSet> &&rlCameraSet,
				std::function<std::unique_ptr<Controllers::SkeletonController> (SimulatorViewer*)> skeletonControllerFactory
			);
			virtual ~OpenxrViewer() override;

			virtual void Update() override;

			// TODO: Replace with Aux.Input system.
			virtual const XrUi::Input::Skeletons::Skeleton *GetSkeleton() const override;
		protected:
			virtual Mockups::Station* GetStation() override;
			virtual Mockups::Orbiting::Orbit* GetStationOrbit() const override;
		private:
			struct Impl;

			std::unique_ptr<detail::HandGestureController> mHandGestures;
			boost::signals2::scoped_connection mHandLeftPalmMovedConnection;
			boost::signals2::scoped_connection mHandRightPalmMovedConnection;

			std::unique_ptr<Impl> mImpl;
			// TODO: Use OpenXR's projection layers instead of Compositor.
			std::unique_ptr<XrUi::Compositor> mCompositor;
			XrUi::detail::Sdl3Window* mSdl3Window;
			Ogre::RenderWindow* mOgreWindow;
			std::unique_ptr<XrUi::View> mViewDebug;

			std::unique_ptr<XrUi::SpatialAnchor> mStationOrbitAnchor;
			std::unique_ptr<Mockups::Orbiting::Orbit> mStationOrbit;
			std::unique_ptr<Mockups::Station> mStation;

			boost::signals2::scoped_connection mWindowResizedConnection;

			void InitializeOpenxr(Ogre::RenderWindow *monoWindow);
			void InitializeOgre();

			virtual void HandleParentChanged(Entity *oldParent, Entity *newParent) override;

			void HandleHandsMoved();

			void HandleWindowResized();
	};
}

#endif

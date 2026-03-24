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

#ifndef Kros_Sdk_Simulator_Mockups_Orbiting_Orbit_hpp
#define Kros_Sdk_Simulator_Mockups_Orbiting_Orbit_hpp

#include <Kros/XrUi/Entity.hpp>
#include <Kros/XrUi/SpatialAnchor.hpp>

namespace Kros::Sdk::Simulator::Mockups::Orbiting
{
	class OrbitHandle;
	class OrbitTrack;
	class OrbitMount;

	//! \brief Orbit system intended for mounting a Station in a way that it can orbit around the user.
	class Orbit :
		public XrUi::Entity
	{
		friend OrbitHandle;

		public:
			Orbit(XrUi::Geometry::Space worldSpace, XrUi::Geometry::Space viewerSpace);
			Orbit(XrUi::Geometry::Space worldSpace, XrUi::Geometry::Space viewerSpace, XrUi::Geometry::Length radius);
			virtual ~Orbit();

			XrUi::Geometry::Space GetAdjustedRootSpace() const;
			XrUi::Geometry::Length GetRadius() const;

			void SetWorldSpace(XrUi::Geometry::Space worldSpace);
			void SetViewerSpace(XrUi::Geometry::Space viewerSpace);

			void SetMountedEntity(Entity *entity);
			void SetMountedEntity(std::shared_ptr<Entity> entity);

			void SetIsHandleEnabled(bool isHandleEnabled);
		private:
			XrUi::Geometry::Length mRadius;

			uint16_t mHandleGrabCount;

			std::unique_ptr<XrUi::SpatialAnchor> mTrackWorldXzAnchor;
			OrbitTrack *mTrackWorldXz;
			std::unique_ptr<XrUi::SpatialAnchor> mTrackViewerXzAnchor;
			OrbitTrack *mTrackViewerXz;
			std::unique_ptr<XrUi::SpatialAnchor> mTrackViewerYzAnchor;
			OrbitTrack *mTrackViewerYz;
			std::unique_ptr<XrUi::SpatialAnchor> mHandleAnchor;
			OrbitHandle *mHandle;
			std::unique_ptr<OrbitMount> mMount;

			std::shared_ptr<XrUi::Geometry::SpaceOrigin> mAdjustedRootSpace;
			boost::signals2::scoped_connection mRootChangedConnection;
			boost::signals2::scoped_connection mHandlePoseChangedConnection;

			void SetRadius(XrUi::Geometry::Length radius);
			void AddHandleGrab();
			void RemoveHandleGrab();

			void UpdateAdjustedRootSpace();
	};
}

#endif

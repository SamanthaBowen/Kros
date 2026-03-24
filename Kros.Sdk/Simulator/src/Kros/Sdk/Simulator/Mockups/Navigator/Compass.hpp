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

#ifndef Kros_Sdk_Simulator_Mockups_Navigator_Compass_hpp
#define Kros_Sdk_Simulator_Mockups_Navigator_Compass_hpp

#include <Kros/Aux/Geolocation/Location.hpp>

#include <Kros/XrUi/Widgets/Widget.hpp>

namespace Kros::XrUi::Geolocation
{
	class Earth;
}

namespace Kros::Sdk::Simulator::Mockups::Navigator
{
	//! \brief Widget that serves as a geolocation compass.
	class Compass :
		public XrUi::Widgets::Widget
	{
		public:
			Compass(XrUi::Geolocation::Earth *earth);
			Compass(XrUi::Geolocation::Earth *earth, std::shared_ptr<XrUi::Widgets::Widget> affixedWidget);

			// TODO: Allow shared_ptr or unique_ptr, transfer ownership to Compass, and store a raw pointer?
			Compass
			(
				XrUi::Geolocation::Earth *earth,
				const Aux::Geolocation::Location &target,
				std::shared_ptr<XrUi::Widgets::Widget> affixedWidget
			);
		private:
			XrUi::Geolocation::Earth *mEarth;
			Aux::Geolocation::Location mTarget;
			mutable std::optional<XrUi::Pose> mTargetPoseCache;
			std::shared_ptr<XrUi::Widgets::Widget> mAffixedEntity;

			boost::signals2::scoped_connection mEarthMovedConnection;

			XrUi::Pose GetTargetPose() const;

			virtual void HandleSizeChanged(const XrUi::Geometry::Size &oldSize, const XrUi::Geometry::Size &newSize) override;
			void HandleEarthMoved(const std::optional<XrUi::Pose> &newPose);
	};
}

#endif

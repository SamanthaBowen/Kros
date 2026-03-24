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

#ifndef Kros_Sdk_Simulator_Mockups_Navigator_Minimap_hpp
#define Kros_Sdk_Simulator_Mockups_Navigator_Minimap_hpp

#include <Kros/Aux/Geolocation/Measurer.hpp>

#include <Kros/XrUi/detail/Parts/IsoscelesTriangularPrism.hpp>
#include <Kros/XrUi/Widgets/Widget.hpp>
#include <Kros/XrUi/Widgets/Features/PictureView.hpp>

namespace Kros::Sdk::Simulator::Mockups::Navigator
{
	//! \brief Widget that serves as a geolocation minimap.
	class Minimap :
		public XrUi::Widgets::Widget
	{
		public:
			Minimap(const std::shared_ptr<Aux::Geolocation::Measurer> &measurer, bool centeredOnYou = true);

			void AddPath(const Aux::Geolocation::Location &start, const Aux::Geolocation::Location &end);
		private:
			class Map :
				public XrUi::MovableEntity
			{
				friend Navigator::Minimap;
			};

			std::shared_ptr<Aux::Geolocation::Measurer> mMeasurer;
			bool mCenteredOnYou;
			Aux::Geolocation::Location mMapOrigin;
			std::unique_ptr<XrUi::detail::Parts::IsoscelesTriangularPrism> mYou;
			std::unique_ptr<Map> mMap;
			std::unique_ptr<XrUi::Widgets::Features::PictureView> mPictureView;

			boost::signals2::scoped_connection mStatusChangedConnection;

			void HandleStatusChanged(const Aux::Geolocation::Status &newStatus);
	};
}

#endif

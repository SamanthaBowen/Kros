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

#ifndef Kros_XrUi_Geolocation_EarthView_hpp
#define Kros_XrUi_Geolocation_EarthView_hpp

#include <Kros/Aux/Geolocation/Measurer.hpp>

#include "Earth.hpp"

namespace Kros::XrUi::Geolocation
{
	/*!
		\brief Holds the Earth and places it relative to itself based on the given geolocation Measurer.

		Having multiples of these for the same Earth is not supported.
	*/
	class EarthView :
		public MovableEntity
	{
		public:
			/*!
				\brief Construct with the given Earth and geolocation Measurer for this.

				\param earth The Earth.
				\param originMeasuer The geolocation Measurer that provides the geolocation of this EarthView.
			*/
			EarthView(Earth *earth, const std::shared_ptr<Aux::Geolocation::Measurer> &originMeasurer);

			Earth *GetEarth();
		private:
			Earth *mEarth;
			std::shared_ptr<Aux::Geolocation::Measurer> mOriginMeasurer;

			const Pose mDefaultEarthPose;

			void HandleOriginStatusChanged(const Aux::Geolocation::Status &newStatus);
	};

	inline Earth *EarthView::GetEarth()
	{
		return mEarth;
	}
}

#endif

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

#ifndef Kros_Aux_Geolocation_Location_hpp
#define Kros_Aux_Geolocation_Location_hpp

#include <optional>
#include <boost/qvm/vec.hpp>
#include <Kros/Utils/Geometry/BoostExtension/qvm_units.hpp>

#include "Ecef.hpp"
#include "Wgs.hpp"

namespace Kros::Aux::Geolocation
{
	//! \brief Represents a position in Earth's reference frame.
	class Location
	{
		public:
			using Angle = boost::units::quantity<boost::units::degree::plane_angle>;
			using Length = boost::units::quantity<boost::units::si::length>;

			// TODO: constexpr Location() = Center of Earth or Null Island? Though we don't want to contribute to the Null Island problem.

			//! \brief Construct from ECEF coordinates.
			explicit Location(boost::qvm::vec<Length, 3> ecef);

			//! \brief Construct from ECEF coordinates.
			Location(const Ecef &ecef);

			//! \brief Construct from WGS coordinates.
			Location(const Wgs &wgs);

			//! \brief Construct from WGS coordinates.
			Location(Angle latitude, Angle longitude, Length altitude);

			operator Ecef() const;
			operator Wgs() const;

			//! \brief Get the WGS latitude.
			const Angle &GetLatitude() const;

			//! \brief Get the WGS longitude.
			const Angle &GetLongitude() const;

			//! \brief Get the WGS altitude.
			const Length &GetAltitude() const;

			//! \brief Get the ECEF coordinates.
			boost::qvm::vec<Length, 3> GetXYZ() const;

			const Length &GetX() const;	//!< Get the ECEF X coordinate.
			const Length &GetY() const;	//!< Get the ECEF Y coordinate.
			const Length &GetZ() const;	//!< Get the ECEF Z coordinate.
		private:
			Ecef mEcef;
			mutable std::optional<Wgs> mWgsCache;
	};

	inline Location::Location(Angle latitude, Angle longitude, Length altitude) :
		Location(Wgs(latitude, longitude, altitude))
	{
	}

	inline Location::operator Ecef() const
	{
		return mEcef;
	}

	inline Location::operator Wgs() const
	{
		if (!mWgsCache)
			mWgsCache = Wgs(mEcef);

		return *mWgsCache;
	}

	inline boost::qvm::vec<Location::Length, 3> Location::GetXYZ() const
	{
		return { GetX(), GetY(), GetZ() };
	}
}

#endif

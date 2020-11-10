#ifndef Unicorn_Aux_Geolocation_Location_hpp
#define Unicorn_Aux_Geolocation_Location_hpp

#include <optional>
#include <boost/qvm/vec.hpp>

#include "Ecef.hpp"
#include "Wgs.hpp"

namespace Unicorn::Aux::Geolocation
{
	/*!
		\brief Represents a position in Earth's reference frame.
	*/
	class Location
	{
		public:
			using Angle = boost::units::quantity<boost::units::degree::plane_angle>;
			using Length = boost::units::quantity<boost::units::si::length>;

			// TODO: constexpr Location() = Center of Earth or Null Island? Though we don't want to contribute to the Null Island problem.

			/*!
				\brief Construct from ECEF coordinates.
			*/
			explicit Location(const boost::qvm::vec<Length, 3> &ecef);

			/*!
				\brief Construct from ECEF coordinates.
			*/
			Location(const Ecef &ecef);

			/*!
				\brief Construct from WGS coordinates.
			*/
			Location(const Wgs &wgs);

			/*!
				\brief Construct from WGS coordinates.
			*/
			Location(Angle latitude, Angle longitude, Length altitude);

			operator Ecef() const;
			operator Wgs() const;

			/*!
				\brief Get the WGS latitude.
			*/
			const Angle &GetLatitude() const;

			/*!
				\brief Get the WGS longitude.
			*/
			const Angle &GetLongitude() const;

			/*!
				\brief Get the WGS altitude.
			*/
			const Length &GetAltitude() const;

			/*!
				\brief Get the ECEF coordinates.
			*/
			boost::qvm::vec<Length, 3> GetXYZ() const;

			/*!
				\brief Get the ECEF coordinates, divided by 1 meter.
			*/
			boost::qvm::vec<double, 3> GetXYZInMeters() const;

			const Length &GetX() const;	//<! Get the ECEF X coordinate.
			const Length &GetY() const;	//<! Get the ECEF Y coordinate.
			const Length &GetZ() const;	//<! Get the ECEF Z coordinate.

			double GetLatitudeInDegrees() const;	//<! Get the WGS Latitude, divided by 1°.
			double GetLongitudeInDegrees() const;	//<! Get the WGS Longitude, divided by 1°.
			double GetAltitudeInMeters() const;		//<! Get the WGS Altitude, divided by 1 meter.

			double GetXInMeters() const;	//<! Get the ECEF X coordinate, divided by 1 meter.
			double GetYInMeters() const;	//<! Get the ECEF Y coordinate, divided by 1 meter.
			double GetZInMeters() const;	//<! Get the ECEF Z coordinate, divided by 1 meter.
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

	inline double Location::GetLatitudeInDegrees() const
	{
		return GetLatitude() / boost::units::degree::degrees;
	}

	inline double Location::GetLongitudeInDegrees() const
	{
		return GetLongitude() / boost::units::degree::degrees;
	}

	inline double Location::GetAltitudeInMeters() const
	{
		return GetAltitude() / boost::units::si::meters;
	}

	inline boost::qvm::vec<Location::Length, 3> Location::GetXYZ() const
	{
		return { GetX(), GetY(), GetZ() };
	}

	inline boost::qvm::vec<double, 3> Location::GetXYZInMeters() const
	{
		return { GetXInMeters(), GetYInMeters(), GetZInMeters() };
	}

	inline double Location::GetXInMeters() const
	{
		return GetX() / boost::units::si::meters;
	}

	inline double Location::GetYInMeters() const
	{
		return GetY() / boost::units::si::meters;
	}

	inline double Location::GetZInMeters() const
	{
		return GetZ() / boost::units::si::meters;
	}
}

#endif

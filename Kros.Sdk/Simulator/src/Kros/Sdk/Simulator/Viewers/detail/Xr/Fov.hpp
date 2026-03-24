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

#ifndef Xr_Fov_hpp
#define Xr_Fov_hpp

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/plane_angle.hpp>
#include <openxr/openxr.h>

#include <Kros/Utils/Geometry/Fov.hpp>

namespace Xr
{
	class Fov
	{
		public:
			using Angle = boost::units::quantity<boost::units::si::plane_angle, float>;

			Fov() = default;
			constexpr Fov(XrFovf internal);

			constexpr operator XrFovf() const;
			constexpr operator Kros::Utils::Geometry::Fov() const;

			constexpr Angle GetLeft() const;
			constexpr Angle GetRight() const;
			constexpr Angle GetUp() const;
			constexpr Angle GetDown() const;
		private:
			XrFovf mInternal;
	};

	inline constexpr Fov::Fov(XrFovf internal) :
		mInternal(internal)
	{
	}

	inline constexpr Fov::operator XrFovf() const
	{
		return mInternal;
	}

	inline constexpr Fov::operator Kros::Utils::Geometry::Fov() const
	{
		Kros::Utils::Geometry::Fov result;

		result.Left = GetLeft();
		result.Right = GetRight();
		result.Top = GetUp();
		result.Bottom = GetDown();

		return result;
	}

	inline constexpr Fov::Angle Fov::GetLeft() const
	{
		return Angle::from_value(mInternal.angleLeft);
	}
	
	inline constexpr Fov::Angle Fov::GetRight() const
	{
		return Angle::from_value(mInternal.angleRight);
	}
	
	inline constexpr Fov::Angle Fov::GetUp() const
	{
		return Angle::from_value(mInternal.angleUp);
	}
	
	inline constexpr Fov::Angle Fov::GetDown() const
	{
		return Angle::from_value(mInternal.angleDown);
	}
}

#endif

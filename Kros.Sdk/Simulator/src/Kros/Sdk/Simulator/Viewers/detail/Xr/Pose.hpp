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

#ifndef Xr_Pose_hpp
#define Xr_Pose_hpp

#include <openxr/openxr.h>
#include <Kros/XrUi/Pose.hpp>

#include "Quaternion.hpp"
#include "Vector.hpp"

namespace Xr
{
	class Pose
	{
		public:
			static const Pose Identity;

			constexpr Pose(const XrPosef &other);
			Pose(const Kros::XrUi::Pose &other);

			constexpr operator const XrPosef &() const;
			operator Kros::XrUi::Pose() const;

			constexpr Quaternion GetOrientation() const;
			constexpr Vector3 GetPosition() const;
		private:
			XrPosef mInternal;
	};

	inline constexpr Pose::Pose(const XrPosef &other) :
		mInternal(other)
	{
	}

	inline constexpr const Pose Pose::Identity(XrPosef { { 0, 0, 0, 1}, { 0, 0, 0 } });

	inline Pose::Pose(const Kros::XrUi::Pose &other)
	{
		mInternal.orientation.x = X(other.Orientation);
		mInternal.orientation.y = Y(other.Orientation);
		mInternal.orientation.z = Z(other.Orientation);
		mInternal.orientation.w = S(other.Orientation);
		
		mInternal.position.x = X(other.Position) / boost::units::si::meters;
		mInternal.position.y = Y(other.Position) / boost::units::si::meters;
		mInternal.position.z = Z(other.Position) / boost::units::si::meters;
	}

	inline constexpr Pose::operator const XrPosef &() const
	{
		return mInternal;
	}

	inline Pose::operator Kros::XrUi::Pose() const
	{
		Kros::XrUi::Pose pose;
		
		pose.Orientation =
			normalized
			(
				boost::qvm::quat<double>
				{
					mInternal.orientation.w,
					mInternal.orientation.x,
					mInternal.orientation.y,
					mInternal.orientation.z
				}
			);
		
		pose.Position =
			boost::qvm::vec<Kros::XrUi::Geometry::Length, 3>
			{
				mInternal.position.x * boost::units::si::meters,
				mInternal.position.y * boost::units::si::meters,
				mInternal.position.z * boost::units::si::meters
			};
		
		return pose;
	}

	inline constexpr Quaternion Pose::GetOrientation() const
	{
		return mInternal.orientation;
	}

	inline constexpr Vector3 Pose::GetPosition() const
	{
		return mInternal.position;
	}
}

#endif

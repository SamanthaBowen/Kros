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

#ifndef Xr_Quaternion_hpp
#define Xr_Quaternion_hpp

#include <boost/qvm/quat.hpp>
#include <boost/qvm/quat_operations.hpp>

namespace Xr
{
	class Quaternion
	{
		public:
			constexpr Quaternion(XrQuaternionf value);

			constexpr operator XrQuaternionf() const;
			explicit operator boost::qvm::quat<double>() const;
		private:
			XrQuaternionf mInternal;
	};

	inline constexpr Quaternion::Quaternion(XrQuaternionf value) :
		mInternal(value)
	{
	}

	inline constexpr Quaternion::operator XrQuaternionf() const
	{
		return mInternal;
	}
	
	inline Quaternion::operator boost::qvm::quat<double>() const
	{
		return
			boost::qvm::normalized
			(
				boost::qvm::quat<double>
				{
					mInternal.w,
					mInternal.x,
					mInternal.y,
					mInternal.z
				}
			);
	}
}

#endif

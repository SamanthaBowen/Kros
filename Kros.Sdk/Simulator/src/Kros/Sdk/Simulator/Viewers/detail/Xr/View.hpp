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

#ifndef Xr_View_hpp
#define Xr_View_hpp

#include <optional>
#include <boost/qvm/quat.hpp>
#include <boost/qvm/quat_operations.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>
#include <openxr/openxr.h>

#include "Fov.hpp"
#include "Pose.hpp"

namespace Xr
{
	class View
	{
		public:
			constexpr View();
			constexpr View(const XrView &internal);
			
			constexpr operator XrView &();
			constexpr operator const XrView &() const;
			
			constexpr void *GetNext() const;
			constexpr void SetNext(void *next);
			
			constexpr std::optional<boost::qvm::quat<double>> GetOrientation() const;
			constexpr std::optional<boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3>> GetPosition() const;
			constexpr void InvalidateOrientation();
			constexpr void InvalidatePosition();
			constexpr std::optional<Pose> GetPose() const;
			
			constexpr Fov GetFov() const;
		private:
			XrView mInternal;
			bool mIsOrientationValid;
			bool mIsPositionValid;
	};
	
	inline constexpr View::View() :
		mInternal({ XR_TYPE_VIEW }),
		mIsOrientationValid(true),
		mIsPositionValid(true)
	{
	}
	
	inline constexpr View::View(const XrView &internal) :
		mInternal(internal),
		mIsOrientationValid(true),
		mIsPositionValid(true)
	{
	}
	
	inline constexpr View::operator XrView &()
	{
		return mInternal;
	}
	
	inline constexpr View::operator const XrView &() const
	{
		return mInternal;
	}
	
	inline constexpr void *View::GetNext() const
	{
		return mInternal.next;
	}
	
	inline constexpr void View::SetNext(void *next)
	{
		mInternal.next = next;
	}
	
	inline constexpr std::optional<boost::qvm::quat<double>> View::GetOrientation() const
	{
		if (mIsOrientationValid)
		{
			return
				normalized
				(
					boost::qvm::quat<double>
					{
						mInternal.pose.orientation.w,
						mInternal.pose.orientation.x,
						mInternal.pose.orientation.y,
						mInternal.pose.orientation.z
					}
				);
		}
		else
			return std::nullopt;
	}
	
	inline constexpr std::optional<boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3>> View::GetPosition() const
	{
		if (mIsPositionValid)
		{
			return
				boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3>
				{
					mInternal.pose.position.x * boost::units::si::meters,
					mInternal.pose.position.y * boost::units::si::meters,
					mInternal.pose.position.z * boost::units::si::meters
				};
		}
		else
			return std::nullopt;
	}
	
	inline constexpr void View::InvalidateOrientation()
	{
		mIsOrientationValid = false;
	}
	
	inline constexpr void View::InvalidatePosition()
	{
		mIsPositionValid = false;
	}
	
	inline constexpr std::optional<Pose> View::GetPose() const
	{
		if (mIsOrientationValid and mIsPositionValid)
			return mInternal.pose;
		else
			return std::nullopt;
	}
	
	inline constexpr Fov View::GetFov() const
	{
		return mInternal.fov;
	}
}

#endif

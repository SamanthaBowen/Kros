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

#ifndef Xr_Path_hpp
#define Xr_Path_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class Path
	{
		public:
			static const Path Null;
			
			constexpr Path();
			constexpr Path(XrPath internal);
			
			constexpr operator XrPath() const;
		private:
			XrPath mInternal;
	};
	
	inline constexpr Path::Path() :
		mInternal(XR_NULL_PATH)
	{
	}
	
	inline constexpr Path::Path(XrPath internal) :
		mInternal(internal)
	{
	}
	
	inline constexpr static const Path Null = Path();
	
	inline constexpr Path::operator XrPath() const
	{
		return mInternal;
	}
}

#endif

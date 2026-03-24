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

#ifndef Xr_ReferenceSpaceFrame_hpp
#define Xr_ReferenceSpaceFrame_hpp

#include <openxr/openxr.h>

namespace Xr
{
	class ReferenceSpaceFrame
	{
		public:
			constexpr static const XrReferenceSpaceType View = XR_REFERENCE_SPACE_TYPE_VIEW;
			constexpr static const XrReferenceSpaceType Local = XR_REFERENCE_SPACE_TYPE_LOCAL;
			constexpr static const XrReferenceSpaceType Stage = XR_REFERENCE_SPACE_TYPE_STAGE;
			
			ReferenceSpaceFrame() = default;
			constexpr ReferenceSpaceFrame(XrReferenceSpaceType internal);
			
			constexpr operator XrReferenceSpaceType() const;
		private:
			XrReferenceSpaceType mInternal;
	};
	
	inline constexpr ReferenceSpaceFrame::ReferenceSpaceFrame(XrReferenceSpaceType internal) :
		mInternal(internal)
	{
	}
	
	inline constexpr ReferenceSpaceFrame::operator XrReferenceSpaceType() const
	{
		return mInternal;
	}
}

#endif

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

#ifndef Xr_Events_CompositionLayer_hpp
#define Xr_Events_CompositionLayer_hpp

#include <openxr/openxr.h>

namespace Xr
{
	using CompositionLayerFlags = XrCompositionLayerFlags;
	
	class CompositionLayer
	{
		public:
			virtual ~CompositionLayer() = default;
			
			virtual operator const XrCompositionLayerBaseHeader &() const = 0;
			
			virtual XrStructureType GetType() const = 0;
			
			virtual const void *GetNext() const = 0;
			virtual void SetNext(const void *next) = 0;
			
			virtual CompositionLayerFlags GetFlags() const = 0;
			virtual void SetFlags(CompositionLayerFlags flags) = 0;
			
			virtual XrSpace GetSpace() const = 0;
			virtual void SetSpace(XrSpace space) = 0;
		protected:
			CompositionLayer() = default;
	};
}

#endif

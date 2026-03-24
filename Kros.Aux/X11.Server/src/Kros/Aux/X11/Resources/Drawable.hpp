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

#ifndef Kros_Aux_X11_Drawable_hpp
#define Kros_Aux_X11_Drawable_hpp

#include "Kros/Aux/X11/Size.hpp"

#include "Resource.hpp"

namespace Kros
{
namespace Aux
{
namespace X11
{
	class Drawable :
		public Resource
	{
		public:
			Size GetSize() const;
			uint8_t GetDepth() const;
		protected:
			Drawable(uint32_t id, Size size, uint8_t depth);

			void SetSize(Size size);
			void SetSize(uint16_t width, uint16_t height);
			void SetWidth(uint16_t width);
			void SetHeight(uint16_t height);
		private:
			Size mSize;
			uint8_t mDepth;
	};

	inline Size Drawable::GetSize() const
	{
		return mSize;
	}

	inline void Drawable::SetSize(uint16_t width, uint16_t height)
	{
		SetSize(Size(width, height));
	}

	inline void Drawable::SetWidth(uint16_t width)
	{
		SetSize(width, mSize.Height);
	}

	inline void Drawable::SetHeight(uint16_t height)
	{
		SetSize(mSize.Width, height);
	}

	inline uint8_t Drawable::GetDepth() const
	{
		return mDepth;
	}
}
}
}

#endif

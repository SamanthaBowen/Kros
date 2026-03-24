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

#ifndef Kros_XrUi_TextSelectionSpan_hpp
#define Kros_XrUi_TextSelectionSpan_hpp

#include "Kros/XrUi/detail/Parts/Plane.hpp"

#include "SimpleUiElement.hpp"

namespace Kros::XrUi
{
	class TextSelection;

	//! \brief A contiguous piece of the TextSelection.
	class TextSelectionSpan :
		public SimpleUiElement
	{
		friend TextSelection;

		public:
			TextSelectionSpan();
		protected:
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
		private:
			std::unique_ptr<XrUi::detail::Parts::Plane>
				mPlaneX0, mPlaneX1,
				mPlaneY0, mPlaneY1,
				mPlaneZ0, mPlaneZ1;
	};
}

#endif

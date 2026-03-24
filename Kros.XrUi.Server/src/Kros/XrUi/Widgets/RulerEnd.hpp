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

#ifndef Kros_XrUi_Widgets_RulerEnd_hpp
#define Kros_XrUi_Widgets_RulerEnd_hpp

#include "Kros/XrUi/detail/Parts/Cube.hpp"

#include "Widget.hpp"

namespace Kros::XrUi::Widgets
{
	class RulerEdge;

	//! \brief End point of debug ruler.
	class RulerEnd :
		public Widget
	{
		friend class Widgets::RulerEdge;

		public:
			RulerEnd *GetOpposite();
		protected:
			virtual void HandleSizeChanged(const Geometry::Size &oldSize, const Geometry::Size &newSize) override;
			virtual void HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle) override;
		private:
			std::unique_ptr<XrUi::detail::Parts::Cube> mCube;

			RulerEnd *mOpposite;

			RulerEnd();
	};
}

#endif

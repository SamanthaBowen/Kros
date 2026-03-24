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

#ifndef Kros_XrUi_Scenes_Fonts_Glyph_hpp
#define Kros_XrUi_Scenes_Fonts_Glyph_hpp

#include <boost/qvm/vec.hpp>
#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

namespace Kros::XrUi::Scenes::Fonts
{
	class Font;

	class Glyph
	{
		friend Font;

		public:
			using Length = boost::units::quantity<boost::units::si::length>;

			Glyph(const Glyph& other) = default;
			Glyph(Glyph&& other) = default;

			boost::qvm::vec<Length, 2> GetSize() const;
			boost::qvm::vec<Length, 2> GetBearingForHorizontal() const;
			Length GetHorizontalAdvance() const;
		private:
			boost::qvm::vec<Length, 2> mSize;
			boost::qvm::vec<Length, 2> mHorizontalBearing;
			Length mHorizontalAdvance;

			Glyph(Font font, uint32_t index);
	};
}

#endif

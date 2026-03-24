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

#ifndef Kros_XrUi_Scenes_Fonts_GlyphRasterization_hpp
#define Kros_XrUi_Scenes_Fonts_GlyphRasterization_hpp

#include <boost/qvm/vec.hpp>
#include <Kros/Utils/Pointers/value_ptr.hpp>

#include "Kros/XrUi/Scenes/Images/Image2d.hpp"

#include "FontRasterization.hpp"

namespace Kros::XrUi::Scenes::Fonts
{
	class FontRasterization;

	namespace detail
	{
		class GlyphRasterizationImpl;
	}

	class GlyphRasterization
	{
		friend FontRasterization;

		public:
			GlyphRasterization(const GlyphRasterization& other) = default;
			GlyphRasterization(GlyphRasterization&& other) = default;
			~GlyphRasterization();

			boost::qvm::vec<size_t, 2> GetSize() const;
			Image2d GetImage() const;
		private:
			FontRasterization mFontRasterization;
			uint32_t mIndex;
			detail::GlyphRasterizationImpl* mImpl;

			GlyphRasterization(FontRasterization fontRasterization, uint32_t index, detail::GlyphRasterizationImpl* impl);
	};
}

#endif

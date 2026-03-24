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

#ifndef Kros_XrUi_Scenes_Fonts_Font_hpp
#define Kros_XrUi_Scenes_Fonts_Font_hpp

#include <boost/qvm/vec.hpp>
#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Aux/Fonts/FontDescription.hpp>
#include <Kros/Utils/Geometry/BoxEdges2d.hpp>

#include "FontFace.hpp"

namespace Kros::XrUi::Scenes::Text2d
{
	class FontTextRun;
}

namespace Kros::XrUi::Scenes::Fonts
{
	class FontFace;
	class FontRasterization;
	class Glyph;

	namespace detail
	{
		class FontImpl;
	}

	class Font
	{
		friend FontFace;
		friend Glyph;
		friend Text2d::FontTextRun;

		public:
			using Length = boost::units::quantity<boost::units::si::length>;
			using Density = decltype(1.0 / std::declval<Length>());

			Font();
			Font(FontFace face, Length size);
			~Font();

			bool operator ==(const Font& rhs) const;
			bool operator !=(const Font& rhs) const;

			size_t hash_code() const;

			Kros::Aux::Fonts::FontDescription GetDescription() const;
			FontFace GetFace() const;
			Length GetSize() const;
			Utils::BoxEdges2d<Length> GetMaxBoundingBox() const;
			Density GetInternalUnitDensity() const;
			uint32_t GetGlyphCount() const;
			Glyph GetGlyph(uint32_t index) const;

			FontRasterization GetRasterization(boost::qvm::vec<Density, 2> pixelDensity) const&;
			FontRasterization GetRasterization(boost::qvm::vec<Density, 2> pixelDensity) &&;
			FontRasterization GetRasterization(Density pixelDensity) const&;
			FontRasterization GetRasterization(Density pixelDensity) &&;
		private:
			std::shared_ptr<detail::FontImpl> mImpl;
	};

	inline bool Font::operator ==(const Font& rhs) const
	{
		return
			(GetFace() == rhs.GetFace()) and
			(GetSize() == rhs.GetSize());
	}

	inline bool Font::operator !=(const Font& rhs) const
	{
		return !(*this == rhs);
	}

	inline size_t Font::hash_code() const
	{
		return Utils::combined_hash(GetFace(), GetSize().value());
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::Fonts::Font>
	{
		size_t operator ()(const Kros::XrUi::Scenes::Fonts::Font& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "FontRasterization.hpp"
#include "Glyph.hpp"

#endif

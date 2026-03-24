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

#ifndef Kros_XrUi_Scenes_Fonts_FontRasterization_hpp
#define Kros_XrUi_Scenes_Fonts_FontRasterization_hpp

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <Kros/Utils/Geometry/BoxEdges2d.hpp>
#include <Kros/Utils/Geometry/BoostExtension/qvm_units.hpp>
#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Aux/Fonts/FontDescription.hpp>

#include "Font.hpp"

namespace Kros::XrUi::Scenes::Fonts
{
	class GlyphRasterization;

	namespace detail
	{
		class FontRasterizationImpl;
		class GlyphRasterizationImpl;
	}

	class FontRasterization
	{
		friend Font;
		friend detail::GlyphRasterizationImpl;

		public:
			using Length = boost::units::quantity<boost::units::si::length>;
			using Density = decltype(1.0 / std::declval<Length>());

			FontRasterization(const FontRasterization& rhs);
			FontRasterization(FontRasterization&& rhs);

			~FontRasterization();

			bool operator ==(const FontRasterization& rhs) const;
			bool operator !=(const FontRasterization& rhs) const;

			size_t hash_code() const;

			Font GetFont() const;
			boost::qvm::vec<Density, 2> GetPixelDensity() const;
			Utils::BoxEdges2d<size_t> GetMaxBoundingBoxInPixels() const;
			size_t GetGlyphCount() const;
			GlyphRasterization GetGlyph(size_t index) const;
		private:
			std::shared_ptr<detail::FontRasterizationImpl> mImpl;

			FontRasterization(Font font, boost::qvm::vec<Density, 2> pixelDensity);
	};

	inline bool FontRasterization::operator ==(const FontRasterization& rhs) const
	{
		return
			(GetFont() == rhs.GetFont()) and
			(X(GetPixelDensity()) == X(rhs.GetPixelDensity())) and
			(Y(GetPixelDensity()) == Y(rhs.GetPixelDensity()));
	}

	inline bool FontRasterization::operator !=(const FontRasterization& rhs) const
	{
		return !(*this == rhs);
	}

	inline size_t FontRasterization::hash_code() const
	{
		return
			Utils::combined_hash
			(
				GetFont(), X(GetPixelDensity()).value(), Y(GetPixelDensity()).value()
			);
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::Fonts::FontRasterization>
	{
		size_t operator ()(const Kros::XrUi::Scenes::Fonts::FontRasterization& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "GlyphRasterization.hpp"

#endif

#ifndef Unicorn_Xr_detail_Fonts_FontRasterization_hpp
#define Unicorn_Xr_detail_Fonts_FontRasterization_hpp

#include <memory>
#include <boost/qvm/vec.hpp>
#include <Unicorn/Aux/Fonts/FontDescription.hpp>

#include "FontFace.hpp"
#include "Glyph.hpp"
#include "Rectangle.hpp"

namespace Unicorn::Xr::detail::Fonts
{
	class FontRasterization
	{
		friend FontFace;

		public:
			using Length = boost::units::quantity<boost::units::si::length>;
			using Density = decltype(1.0 / std::declval<Length>());

			FontRasterization(const FontRasterization &other) = default;
			FontRasterization(FontRasterization &&other) = default;
			~FontRasterization();

			const FontFace &GetFace() const;

			Aux::Fonts::FontDescription GetFontDescription() const;
			Rectangle<Length> GetMaxGlyphBoundingBox() const;
			Rectangle<size_t> GetMaxGlyphBoundingBoxInPixels() const;

			Glyph GetGlyph(uint32_t glyphIndex) const;
			Glyph GetGlyphByCodepoint(char32_t codepoint) const;
		private:
			struct Impl;

			std::shared_ptr<Impl> mImpl;

			FontRasterization
			(
				FontFace collection, Length size, boost::qvm::vec<Density, 2> pixelDensity
			);

			void InitializeOgre();
	};
}

#endif

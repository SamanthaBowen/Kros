#ifndef Unicorn_Xr_detail_Fonts_FontRasterization_hpp
#define Unicorn_Xr_detail_Fonts_FontRasterization_hpp

#include <memory>
#include <boost/qvm/vec.hpp>
#include <Unicorn/Aux/Fonts/FontDescription.hpp>
#include <OgreMaterial.h>

#include "Glyph.hpp"
#include "Rectangle.hpp"

namespace Unicorn::Xr::detail::Fonts
{
	class FontFace;

	class FontRasterization
	{
		friend FontFace;

		public:
			using Length = boost::units::quantity<boost::units::si::length>;
			using Density = decltype(1.0 / std::declval<Length>());

			FontRasterization(const FontRasterization &other) = default;
			FontRasterization(FontRasterization &&other) = default;
			~FontRasterization();

			FontRasterization &operator =(const FontRasterization &other) = default;
			FontRasterization &operator =(FontRasterization &&other) = default;

			const FontFace &GetFace() const;

			Aux::Fonts::FontDescription GetFontDescription() const;
			Rectangle<Length> GetMaxGlyphBoundingBox() const;
			Rectangle<size_t> GetMaxGlyphBoundingBoxInPixels() const;

			Glyph GetGlyph(uint32_t glyphIndex) const;
			Glyph GetGlyphByCodepoint(char32_t codepoint) const;

			const std::shared_ptr<Ogre::Material> &GetMaterial() const;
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

#include "FontFace.hpp"

#endif

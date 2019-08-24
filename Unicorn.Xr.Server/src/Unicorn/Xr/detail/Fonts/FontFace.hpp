#ifndef Unicorn_Xr_detail_Fonts_FontFace_hpp
#define Unicorn_Xr_detail_Fonts_FontFace_hpp

#include <memory>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>
#include <boost/qvm/vec.hpp>

#include <Unicorn/Aux/Fonts/FontFaceDescription.hpp>

namespace Unicorn::Xr::detail::Fonts
{
	class FontFaceCollection;
	class FontRasterization;

	class FontFace
	{
		friend FontFaceCollection;
		friend FontRasterization;

		public:
			using Length = boost::units::quantity<boost::units::si::length>;
			using Density = decltype(1.0 / std::declval<Length>());

			FontFace(const FontFace &other) = default;
			FontFace(FontFace &&other) = default;
			~FontFace();

			FontFace &operator =(const FontFace &other) = default;
			FontFace &operator =(FontFace &&other) = default;

			const Aux::Fonts::FontFaceDescription &GetFontDescription() const;
			size_t GetGlyphCount() const;
			size_t GetGlyphIndexByCodepoint(char32_t codepoint) const;

			FontRasterization Rasterize(Length size, boost::qvm::vec<Density, 2> pixelDensity) const;
			FontRasterization Rasterize(Length size, Density pixelDensity) const;
		private:
			struct Impl;

			std::shared_ptr<const Impl> mImpl;

			FontFace(FontFaceCollection collection, size_t index);
	};
}

#include "FontRasterization.hpp"

namespace Unicorn::Xr::detail::Fonts
{
	inline FontRasterization FontFace::Rasterize(Length size, Density pixelDensity) const
	{
		return Rasterize(size, { pixelDensity, pixelDensity });
	}
}

#endif

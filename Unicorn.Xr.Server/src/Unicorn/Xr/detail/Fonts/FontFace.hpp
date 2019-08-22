#ifndef Unicorn_Xr_detail_Fonts_FontFace_hpp
#define Unicorn_Xr_detail_Fonts_FontFace_hpp

#include <memory>
#include <Unicorn/Aux/Fonts/FontFaceDescription.hpp>
#include <harfbuzz/hb.h>

#include <freetype2/ft2build.h>
#include FT_FREETYPE_H

#include "FontFaceCollection.hpp"

namespace Unicorn::Xr::detail::Fonts
{
	class FontRasterization;

	class FontFace
	{
		friend FontRasterization;

		public:
			FontFace(const FontFace &other) = default;
			FontFace(FontFace &&other) = default;
			~FontFace();

			const Aux::Fonts::FontFaceDescription &GetFontDescription() const;
			size_t GetGlyphCount() const;
			size_t GetGlyphIndexByCodepoint(char32_t codepoint);
		private:
			struct Impl
			{
				FontFaceCollection Collection;
				size_t Index;

				Aux::Fonts::FontFaceDescription Description;

				hb_face_t *Harfbuzz;
				FT_Face Freetype;

				Impl(FontFaceCollection collection, size_t index);
				~Impl();
			};

			std::shared_ptr<const Impl> mImpl;

			FontFace(FontFaceCollection collection, size_t index);
	};
}

#endif

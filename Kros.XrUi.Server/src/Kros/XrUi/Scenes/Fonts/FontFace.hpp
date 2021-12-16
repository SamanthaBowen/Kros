#ifndef Kros_XrUi_Scenes_Fonts_FontFace_hpp
#define Kros_XrUi_Scenes_Fonts_FontFace_hpp

#include <memory>
#include <Kros/Aux/Fonts/FontFaceDescription.hpp>

namespace Kros::XrUi::Scenes::Fonts
{
	class FontFaceCollection;
	class Font;
	class Glyph;

	namespace detail
	{
		class FontFaceImpl;
		class FontImpl;
		class FontRasterizationImpl;
		class GlyphRasterizationImpl;
	}

	class FontFace
	{
		friend FontFaceCollection;
		friend Font;
		friend Glyph;
		friend detail::FontRasterizationImpl;
		friend detail::FontImpl;
		friend detail::GlyphRasterizationImpl;

		public:
			bool operator ==(const FontFace& rhs) const;
			bool operator !=(const FontFace& rhs) const;

			const Aux::Fonts::FontFaceDescription& GetDescription() const;
			double GetInternalUnitsPerEm() const;
			size_t GetGlyphCount() const;
		private:
			std::shared_ptr<detail::FontFaceImpl> mImpl;

			FontFace(std::shared_ptr<detail::FontFaceImpl> impl);
	};

	inline bool FontFace::operator ==(const FontFace& rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	inline bool FontFace::operator !=(const FontFace& rhs) const
	{
		return mImpl != rhs.mImpl;
	}
}

#endif

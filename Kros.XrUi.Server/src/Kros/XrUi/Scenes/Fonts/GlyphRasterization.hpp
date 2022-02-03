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

#ifndef Kros_XrUi_Scenes_Text2d_GlyphMap_hpp
#define Kros_XrUi_Scenes_Text2d_GlyphMap_hpp

#include <boost/qvm/vec.hpp>
#include <Kros/Utils/Geometry/BoxEdges2d.hpp>

#include "Kros/XrUi/Scenes/TextureUnitView.hpp"
#include "Kros/XrUi/Scenes/Images/ImageHandle.hpp"
#include "Kros/XrUi/Scenes/Fonts/FontRasterization.hpp"

namespace Kros::XrUi::Scenes::Text2d
{
	class GlyphMap
	{
		public:
			GlyphMap(Fonts::FontRasterization fontRasterization, std::pair<uint32_t, uint32_t> glyphRange);
			GlyphMap(Fonts::FontRasterization fontRasterization);

			ImageHandle GetImage() const;
			std::shared_ptr<TextureUnitView> GetTextureUnitView() const;
			Utils::BoxEdges2d<double> GetGlyph(uint32_t index) const;
		private:
			Fonts::FontRasterization mFontRasterization;
			std::pair<uint32_t, uint32_t> mGlyphRange;
			ImageHandle mImage;
			boost::qvm::vec<size_t, 2> mImageSize;
			std::shared_ptr<TextureUnitView> mTextureUnitView;
	};
}

#endif

#include "GlyphMap.hpp"

#include <Kros/Aux/Graphics/Colors/Color.hpp>
#include <Kros/Aux/Graphics/Colors/Rgb.hpp>

#include "Kros/XrUi/Scenes/Images/Image2d.hpp"
#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::Aux::Media::Video;

using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::Fonts;
using namespace Kros::XrUi::Scenes::Text2d;

GlyphMap::GlyphMap(FontRasterization fontRasterization, pair<uint32_t, uint32_t> glyphRange) :
	mFontRasterization(move(fontRasterization)),
	mGlyphRange(glyphRange)
{
	/*
		TODO: Make sure GetSize will work correctly.
		It will only work correctly if Left and Right values are absolute and not context-dependant (e.g. left=5 needs to mean 5 to the right).
	*/
	const auto maxBoundingBoxSize = mFontRasterization.GetMaxBoundingBoxInPixels().GetSize();

	mImageSize = { X(maxBoundingBoxSize), (glyphRange.second - glyphRange.first) * Y(maxBoundingBoxSize) };
	Image2d image(PixelImageEncoding::R8G8B8A8, mImageSize);

	for (auto& pixel : image.GetPixelBuffer().GetView<Rgba<uint8_t>>())
		pixel = Rgba<uint8_t>(0, 0, 0, 0);

	for (uint32_t i = glyphRange.first; i < glyphRange.second; ++i)
		image.Blit(mFontRasterization.GetGlyph(i).GetImage(), vec<size_t, 2> { 0, (i - glyphRange.first) * Y(maxBoundingBoxSize) });
	
	mImage = Renderer::GetInstance()->MakeImage(move(image));

	mTextureUnitView = make_shared<TextureUnitView>(mImage);
}

GlyphMap::GlyphMap(FontRasterization fontRasterization) :
	GlyphMap(fontRasterization, { 0, fontRasterization.GetGlyphCount() })
{
}

ImageHandle GlyphMap::GetImage() const
{
	return mImage;
}

shared_ptr<TextureUnitView> GlyphMap::GetTextureUnitView() const
{
	return mTextureUnitView;
}

BoxEdges2d<double> GlyphMap::GetGlyph(uint32_t index) const
{
	const auto maxBoundingBoxSize = mFontRasterization.GetMaxBoundingBoxInPixels().GetSize();
	const auto glyphSize = mFontRasterization.GetGlyph(index).GetSize();

	index -= mGlyphRange.first;

	BoxEdges2d<double> edges;

	edges.Bottom = double(index * Y(maxBoundingBoxSize))/Y(mImageSize);
	edges.Top = edges.Bottom + double(Y(glyphSize))/Y(mImageSize);
	edges.Left = 0;
	edges.Right = double(X(glyphSize))/X(mImageSize);

	return edges;
}

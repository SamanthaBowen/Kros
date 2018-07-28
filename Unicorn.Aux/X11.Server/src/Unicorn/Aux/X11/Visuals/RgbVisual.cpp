#include "RgbVisual.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::detail;

RgbVisual::RgbVisual
(
	uint32_t id,
	VisualClass class_,
	uint8_t bitsPerPixel,
	uint8_t bitsPerRgbComponent,
	uint16_t colormapSize,
	PixelMask redMask,
	PixelMask greenMask,
	PixelMask blueMask
) :
	Visual(id, class_, bitsPerPixel, bitsPerRgbComponent, colormapSize, redMask, greenMask, blueMask)
{
}

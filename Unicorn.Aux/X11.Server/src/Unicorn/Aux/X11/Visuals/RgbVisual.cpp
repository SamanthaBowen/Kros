#include "RgbVisual.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;

RgbVisual::RgbVisual
(
	uint32_t id,
	VisualClass class_,
	uint8_t bitsPerPixel,
	uint8_t bitsPerRgbComponent,
	uint16_t colormapSize,
	uint32_t redMask,
	uint32_t greenMask,
	uint32_t blueMask
) :
	Visual(id, class_, bitsPerPixel, bitsPerRgbComponent, colormapSize, redMask, greenMask, blueMask)
{
}

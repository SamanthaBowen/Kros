#include "Visual.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;

Visual::Visual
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
	IdentifiedObject(id),
	mClass(class_),
	mBitsPerPixel(bitsPerPixel),
	mBitsPerRgbComponent(bitsPerRgbComponent),
	mColormapSize(colormapSize),
	mRedMask(redMask),
	mGreenMask(greenMask),
	mBlueMask(blueMask)
{
}

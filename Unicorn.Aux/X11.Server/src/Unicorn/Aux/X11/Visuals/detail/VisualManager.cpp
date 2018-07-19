#include "VisualManager.hpp"

#include "../Visual.hpp"
#include "../RgbVisual.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::detail;

Visual *VisualManager::CreateVisual
(
	uint32_t id,
	VisualClass class_,
	uint8_t bitsPerPixel,
	uint8_t bitsPerRgbComponent,
	uint16_t colormapSize,
	uint32_t redMask,
	uint32_t greenMask,
	uint32_t blueMask
)
{
	Visual *visual;

	switch (class_)
	{
		case VisualClass::PseudoColor:
		case VisualClass::GrayScale:
		case VisualClass::StaticColor:
		case VisualClass::StaticGray:
			visual = new Visual(id, class_, bitsPerPixel, bitsPerRgbComponent, colormapSize, redMask, greenMask, blueMask);
			break;
		case VisualClass::DirectColor:
		case VisualClass::TrueColor:
			visual = new RgbVisual(id, class_, bitsPerPixel, bitsPerRgbComponent, colormapSize, redMask, greenMask, blueMask);
			break;
		default:
			throw logic_error("Invalid Visual Type");
	}

	AddObject(visual);
	return visual;
}

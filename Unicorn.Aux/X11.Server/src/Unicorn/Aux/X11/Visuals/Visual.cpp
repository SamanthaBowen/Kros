#include "Visual.hpp"

#include "Unicorn/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::detail;
using namespace Unicorn::Aux::X11::LowProtocol;

Visual::Visual
(
	uint32_t id,
	VisualClass class_,
	uint8_t depth,
	uint8_t bitsPerRgbComponent,
	uint16_t colormapSize,
	PixelMask redMask,
	PixelMask greenMask,
	PixelMask blueMask,
	Blob<4> &&unused
) :
	IdentifiedObject(id),
	mClass(class_),
	mDepth(depth),
	mBitsPerRgbComponent(bitsPerRgbComponent),
	mColormapSize(colormapSize),
	mRedMask(redMask),
	mGreenMask(greenMask),
	mBlueMask(blueMask),
	mUnused(move(unused))
{
}

/*
	X11 Format:
		Visual* Id
		VisualClass(uint8) VisualClass
		uint8 BitsPerRgbComponent
		uint16 ColormapSize
		PixelMask RedMask
		PixelMask GreenMask
		PixelMask BlueMask
		byte[4] unused
*/
void Visual::Write(BlobWriter &writer)
{
	writer.Write(GetId());
	writer.Write(uint8_t(mClass));
	writer.Write(mBitsPerRgbComponent);
	writer.Write(mColormapSize);
	writer.Write(mRedMask);
	writer.Write(mGreenMask);
	writer.Write(mBlueMask);
	writer.Write(mUnused);
}

void Visual::SetGlxInfo(const VisualGlxInfo &glxInfo)
{
	mGlxInfo = make_unique<VisualGlxInfo>(glxInfo);
}

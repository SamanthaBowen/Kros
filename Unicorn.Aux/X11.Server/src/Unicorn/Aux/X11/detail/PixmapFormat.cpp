#include "PixmapFormat.hpp"

#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::detail;

/*
	X11 Format:
		uint8 Depth
		uint8 BitsPerPixel
		uint8 ScanlinePad;
		byte[5] pad
*/

void PixmapFormat::Read(LowProtocol::BlobReader &reader, PixmapFormat &in)
{
	uint8_t pad[5];

	reader.Read(in.Depth);
	reader.Read(in.BitsPerPixel);
	reader.Read(in.ScanlinePad);
	reader.Read(pad);
}

void PixmapFormat::Write(LowProtocol::BlobWriter &writer, const PixmapFormat &out)
{
	uint8_t pad[5];

	writer.Write(out.Depth);
	writer.Write(out.BitsPerPixel);
	writer.Write(out.ScanlinePad);
	writer.Write(pad);
}

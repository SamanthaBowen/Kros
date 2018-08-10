#ifndef Unicorn_Aux_X11_detail_PixmapFormat_hpp
#define Unicorn_Aux_X11_detail_PixmapFormat_hpp

#include <cstdint>

#include "Unicorn/Aux/X11/LowProtocol/Blob.hpp"

namespace Unicorn::Aux::X11
{
	namespace LowProtocol
	{
		class BlobReader;
		class BlobWriter;
	}

	namespace detail
	{
		struct PixmapFormat
		{
			static void Read(LowProtocol::BlobReader &reader, PixmapFormat &in);
			static void Write(LowProtocol::BlobWriter &writer, const PixmapFormat &out);

			uint8_t Depth;
			uint8_t BitsPerPixel;
			uint8_t ScanlinePad;

			private:
				LowProtocol::Blob<5> mPad;
		};
	}
}

#endif

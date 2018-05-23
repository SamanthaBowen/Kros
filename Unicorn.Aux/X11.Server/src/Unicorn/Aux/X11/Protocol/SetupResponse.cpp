#include "SetupResponse.hpp"

#include "Channel.hpp"
#include "BlobReader.hpp"
#include "BlobWriter.hpp"

using namespace std;

using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

/*
	X11 Format of Success Contents:
		uint32 Release
		uint32 ResourceIdBase
		uint32 ResourceIdMask
		uint32 MotionBufferSize
		string (len: uint16) Vendor
		uint16 MaxRequestWordCount
		LISTofSCREEN? (len : uint8) Roots
		LISTofFORMAT? (len : uint8) PixmapFormats
		? ImageByteOrder
		? BitmapBitOrder
		? BitmapScanlineUnit
		? BitmapScanlinePad
		KeyCode MinKeycode;
		KeyCode MaxKeycode?
		Blob<4> _pad;
 */
void SetupResponse::ReadSuccessData(BlobReader &blobReader, size_t &dataLeft)
{
	mSuccessData = SuccessData();

	uint16_t vendorLen;
	uint8_t rootsCount;
	uint8_t pixmapFormatsCount;

	blobReader.Read(mSuccessData->ReleaseNumber);
	blobReader.Read(mSuccessData->ResourceIdBase);
	blobReader.Read(mSuccessData->ResourceIdMask);
	blobReader.Read(mSuccessData->MotionBufferSize);
	blobReader.Read(vendorLen);
	blobReader.Read(mSuccessData->MaxRequestWordCount);
	blobReader.Read(rootsCount);
	blobReader.Read(pixmapFormatsCount);

	mSuccessData->VendorLength = vendorLen;
	mSuccessData->RootsCount = rootsCount;
	mSuccessData->PixmapFormatsCount = pixmapFormatsCount;

	dataLeft -=
		(
			4 + 4 + 4 + 4 +
			2 + 2 + 1 + 1
		);
}

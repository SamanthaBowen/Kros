#include "SetupResponse.hpp"

#include "Channel.hpp"
#include "BlobReader.hpp"
#include "BlobWriter.hpp"

using namespace std;

using namespace Unicorn::Utils;

using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

SetupResponse::SetupResponse(Channel &channel)
{
	auto msg0Reader = BlobReader(channel.Receive(1 + 1 + 2 + 2 + 2), channel.GetEndian());

	uint8_t reasonLen;

	msg0Reader.Read((uint8_t &)(mData.Result));
	msg0Reader.Read(reasonLen);
	msg0Reader.Read(mData.Version.Major);
	msg0Reader.Read(mData.Version.Minor);
	msg0Reader.Read(mData.AdditionalWordCount);

	const size_t additionalSize = 4 * mData.AdditionalWordCount;

	{
		auto msg1Reader = BlobReader(channel.Receive(additionalSize), channel.GetEndian());
		size_t extraSize = additionalSize;

		mData.Reason.resize(reasonLen);
		msg1Reader.Read(array_proxy(mData.Reason.data(), reasonLen));
		extraSize -= reasonLen;

		if (mData.Result == SetupResult::Success)
			ReadSuccessData(msg1Reader, extraSize);

		msg1Reader.Read(mExtra, extraSize);
	}
}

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

void SetupResponse::Write(Channel &channel)
{
	auto blobWriter = BlobWriter(channel.GetEndian());

	const uint8_t reasonLen = mData.Reason.size();

	blobWriter.Write((const uint8_t &)(mData.Result));
	blobWriter.Write(reasonLen);
	blobWriter.Write(mData.Version.Major);
	blobWriter.Write(mData.Version.Minor);
	blobWriter.Write(mData.AdditionalWordCount);

	blobWriter.Write(array_view(mData.Reason.data(), reasonLen));

	if (mData.Result == SetupResult::Success)
	{
		blobWriter.Write(mSuccessData->ReleaseNumber);
		blobWriter.Write(mSuccessData->ResourceIdBase);
		blobWriter.Write(mSuccessData->ResourceIdMask);
		blobWriter.Write(mSuccessData->MotionBufferSize);
		blobWriter.Write(mSuccessData->VendorLength);
		blobWriter.Write(mSuccessData->MaxRequestWordCount);
		blobWriter.Write(mSuccessData->RootsCount);
		blobWriter.Write(mSuccessData->PixmapFormatsCount);
	}

	blobWriter.Write(array_view(mExtra.data(), mExtra.size()));

	channel.Send(blobWriter.Build());
}

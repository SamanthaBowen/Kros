/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "SetupResponse.hpp"

#include <Kros/Utils/Math/Functions.hpp>

#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace boost::endian;
using namespace Kros::Utils::Math;

using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::detail;
using namespace Kros::Aux::X11::Protocol;

namespace
{
	enum class ImageEndian :
		uint8_t
	{
		Little	= 0,
		Big		= 1,
	};
}

/*
	X11 Format of Success Contents:
		uint32 Release
		uint32 ResourceIdBase
		uint32 ResourceIdMask
		uint32 MotionBufferSize
		uint16 Vendor.length
		uint16 MaxRequestWordCount
		uint8 Roots.length
		uint8 PixmapFormats.length
		ImageEndian ImageByteOrder
		ImageEndian BitmapBitOrder
		uint8_t BitmapScanlineUnit
		uint8_t BitmapScanlinePad
		KeyCode MinKeycode;
		KeyCode MaxKeycode;
		Blob<4> _pad;
		string Vendor
		(pad align 4)
		vector<Format> PixmapFormats;
		vector<Screen> Roots;
*/

void SetupResponse::ReadSuccessData(Server &server, LowProtocol::BlobReader &reader)
{
	mSuccessData = SuccessData();

	uint16_t vendorLen;
	uint8_t rootsCount;
	uint8_t pixmapFormatsCount;
	ImageEndian imageByteOrder;

	reader.Read(mSuccessData->ReleaseNumber);
	reader.Read(mSuccessData->ResourceIdBase);
	reader.Read(mSuccessData->ResourceIdMask);
	reader.Read(mSuccessData->MotionBufferSize);

	reader.Read(vendorLen);
	reader.Read(mSuccessData->MaxRequestWordCount);

	reader.Read(rootsCount);
	reader.Read(pixmapFormatsCount);
	reader.Read((uint8_t&)imageByteOrder);
	reader.Read((uint8_t&)mSuccessData->BitmapBitOrder);

	reader.Read(mSuccessData->BitmapScanlineUnitSize);
	reader.Read(mSuccessData->BitmapScanlinePad);
	reader.Read(mSuccessData->MinKeyCode);
	reader.Read(mSuccessData->MaxKeyCode);

	reader.Read(mSuccessData->Pad0);

	mSuccessData->Vendor.resize(vendorLen);
	reader.Read(mSuccessData->Vendor.data(), vendorLen);
	reader.Read(mSuccessData->Pad1.data(), 4*divide_round_away_from_zero(vendorLen, 4) - vendorLen);

	mSuccessData->PixmapFormats.resize(pixmapFormatsCount);
	for (uint8_t i = 0; i < pixmapFormatsCount; ++i)
		PixmapFormat::Read(reader, mSuccessData->PixmapFormats.at(i));

	for (uint8_t i = 0; i < rootsCount; ++i)
		mSuccessData->Roots.push_back(server.ReadTrueScreen(reader));

	switch (imageByteOrder)
	{
		case ImageEndian::Little:
			mSuccessData->ImageByteOrder = order::little;
			break;
		case ImageEndian::Big:
			mSuccessData->ImageByteOrder = order::big;
			break;
		default:
			throw logic_error("Invalid Byte Order");
	}
}

void SetupResponse::WriteSuccessData(LowProtocol::BlobWriter &writer) const
{
	const uint16_t vendorLen = mSuccessData->Vendor.length();
	const uint8_t rootsCount = 	mSuccessData->Roots.size();
	const uint8_t pixmapFormatsCount = mSuccessData->PixmapFormats.size();
	ImageEndian imageByteOrder;

	switch (mSuccessData->ImageByteOrder)
	{
		case order::little:
			imageByteOrder = ImageEndian::Little;
			break;
		case order::big:
			imageByteOrder = ImageEndian::Big;
			break;
		default:
			throw logic_error("Invalid Byte Order");
	}

	writer.Write(mSuccessData->ReleaseNumber);
	writer.Write(mSuccessData->ResourceIdBase);
	writer.Write(mSuccessData->ResourceIdMask);
	writer.Write(mSuccessData->MotionBufferSize);

	writer.Write(vendorLen);
	writer.Write(mSuccessData->MaxRequestWordCount);

	writer.Write(rootsCount);
	writer.Write(pixmapFormatsCount);
	writer.Write(uint8_t(imageByteOrder));
	writer.Write(uint8_t(mSuccessData->BitmapBitOrder));

	writer.Write(mSuccessData->BitmapScanlineUnitSize);
	writer.Write(mSuccessData->BitmapScanlinePad);
	writer.Write(mSuccessData->MinKeyCode);
	writer.Write(mSuccessData->MaxKeyCode);

	writer.Write(mSuccessData->Pad0);

	writer.Write(mSuccessData->Vendor.data(), mSuccessData->Vendor.size());
	writer.Write(mSuccessData->Pad1.data(), 4*divide_round_away_from_zero(vendorLen, 4) - vendorLen);

	for (auto &&pixmapFormat : mSuccessData->PixmapFormats)
		PixmapFormat::Write(writer, pixmapFormat);

	for (auto &&root : mSuccessData->Roots)
		root->Write(writer);
}

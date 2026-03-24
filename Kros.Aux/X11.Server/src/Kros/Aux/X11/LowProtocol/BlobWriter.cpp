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

#include "BlobWriter.hpp"

#include <Kros/Utils/Math/Functions.hpp>

using namespace std;
using namespace boost::endian;
using namespace Kros::Utils::Math;

using namespace Kros::Aux::Graphics::Colors;

using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::detail;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;
using namespace Kros::Aux::X11::Shapes;

BlobWriter::BlobWriter(boost::endian::order endian) :
	mEndian(endian)
{
}

Blob<ArbitrarySize> BlobWriter::Build()
{
	vector<char> dataToMove;
	swap(dataToMove, mData);

	return Blob<ArbitrarySize>(move(dataToMove));
}

void BlobWriter::Write(bool out)
{
	Write(out ? uint8_t(1) : uint8_t(0));
}

void BlobWriter::Write(char out)
{
	WriteImpl(&out);
}

void BlobWriter::Write(char16_t out)
{
	WriteImpl(&out);
}

void BlobWriter::Write(int8_t out)
{
	WriteImpl(&out);
}

void BlobWriter::Write(int16_t out)
{
	WriteImpl(&out);
	to_channel_inplace(out);
}

void BlobWriter::Write(int32_t out)
{
	WriteImpl(&out);
	to_channel_inplace(out);
}

void BlobWriter::Write(int64_t out)
{
	WriteImpl(&out);
	to_channel_inplace(out);
}

void BlobWriter::Write(uint8_t out)
{
	WriteImpl(&out);
}

void BlobWriter::Write(uint16_t out)
{
	WriteImpl(&out);
	to_channel_inplace(out);
}

void BlobWriter::Write(uint32_t out)
{
	WriteImpl(&out);
	to_channel_inplace(out);
}

void BlobWriter::Write(uint64_t out)
{
	WriteImpl(&out);
	to_channel_inplace(out);
}

void BlobWriter::Write(const Rgb<uint16_t> &out)
{
	Write(out.R);
	Write(out.G);
	Write(out.B);

	uint16_t pad = numeric_limits<uint16_t>::max();
	Write(pad);
}

void BlobWriter::Write(KeyCode out)
{
	return Write(uint8_t(out));
}

void BlobWriter::Write(KeySymbol out)
{
	return Write(uint32_t(out));
}

void BlobWriter::Write(Point out)
{
	Write(out.X);
	Write(out.Y);
}

void BlobWriter::Write(PointerButton out)
{
	Write(uint8_t(out));
}

void BlobWriter::Write(Size out)
{
	Write(out.Width);
	Write(out.Height);
}

void BlobWriter::Write(const Host &out)
{
	uint16_t addressLength = out.Address.size();
	array<uint8_t, 4> pad;

	Write(uint8_t(out.Family));
	Write(addressLength);
	Write(out.Address.data(), out.Address.size());
	Write(pad.data(), 4*divide_round_away_from_zero(addressLength, 4) - addressLength);
}

void BlobWriter::Write(Pixel out)
{
	return Write(uint32_t(out));
}

void BlobWriter::Write(PixelMask out)
{
	return Write(uint32_t(out));
}

void BlobWriter::Write(Timestamp out)
{
	return Write(uint32_t(out));
}

void BlobWriter::Write(MajorOpcode out)
{
	return Write(uint8_t(out));
}

void BlobWriter::Write(ResponseType out)
{
	return Write(uint8_t(out));
}

void BlobWriter::Write(ErrorCode out)
{
	return Write(uint8_t(out));
}

void BlobWriter::Write(Xkb::MinorOpcode out)
{
	return Write(uint8_t(out));
}

void BlobWriter::Write(Glx::MinorOpcode out)
{
	return Write(uint8_t(out));
}

void BlobWriter::Write(Arc out)
{
	Write(out.Rectangle);
	Write(out.StartAngle.value());
	Write(out.Length.value());
}

void BlobWriter::Write(Rectangle out)
{
	Write(out.Point);
	Write(out.Size);
}

void BlobWriter::Write(Segment out)
{
	Write(out.Point0);
	Write(out.Point1);
}

template <typename T>
inline void BlobWriter::to_channel_inplace(T &x)
{
	conditional_reverse_inplace(x, boost::endian::order::native, mEndian);
}

template <typename T>
inline void BlobWriter::WriteImpl(const T *result)
{
	WriteImpl(sizeof(T), result);
}

void BlobWriter::WriteImpl(size_t size, const void *result)
{
	mData.insert
	(
		mData.end(),
		reinterpret_cast<const char *>(result),
		reinterpret_cast<const char *>(result) + size
	);
}

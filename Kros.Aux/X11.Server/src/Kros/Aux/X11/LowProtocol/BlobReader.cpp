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

#include "BlobReader.hpp"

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

void BlobReader::Read(bool &in)
{
	uint8_t byte;

	ReadImpl(&byte);

	if (byte == 0)
		in = false;
	else
		in = true;
}

void BlobReader::Read(char &in)
{
	ReadImpl(&in);
}

void BlobReader::Read(char16_t &in)
{
	ReadImpl(&in);
}

void BlobReader::Read(int8_t &in)
{
	ReadImpl(&in);
}

void BlobReader::Read(int16_t &in)
{
	ReadImpl(&in);
	to_native_inplace(in);
}

void BlobReader::Read(int32_t &in)
{
	ReadImpl(&in);
	to_native_inplace(in);
}

void BlobReader::Read(int64_t &in)
{
	ReadImpl(&in);
	to_native_inplace(in);
}

void BlobReader::Read(uint8_t &in)
{
	ReadImpl(&in);
}

void BlobReader::Read(uint16_t &in)
{
	ReadImpl(&in);
	to_native_inplace(in);
}

void BlobReader::Read(uint32_t &in)
{
	ReadImpl(&in);
	to_native_inplace(in);
}

void BlobReader::Read(uint64_t &in)
{
	ReadImpl(&in);
	to_native_inplace(in);
}

void BlobReader::Read(Rgb<uint16_t> &in)
{
	Read(in.R);
	Read(in.G);
	Read(in.B);

	uint16_t pad;
	Read(pad);
}

void BlobReader::Read(KeyCode &in)
{
	Read((uint8_t&)in);
}

void BlobReader::Read(KeySymbol &in)
{
	Read((uint32_t&)in);
}

void BlobReader::Read(Point &in)
{
	Read(in.X);
	Read(in.Y);
}

void BlobReader::Read(PointerButton &in)
{
	Read((uint8_t&)(in));
}

void BlobReader::Read(Size &in)
{
	Read(in.Width);
	Read(in.Height);
}

void BlobReader::Read(Host &in)
{
	uint16_t addressLength;
	array<uint8_t, 4> pad;

	Read((uint8_t&)(in.Family));
	Read(addressLength);

	in.Address.resize(addressLength);
	Read(in.Address.data(), in.Address.size());
	Read(pad.data(), 4*divide_round_away_from_zero(addressLength, 4) - addressLength);
}

void BlobReader::Read(Pixel &in)
{
	Read((uint32_t&)(in));
}

void BlobReader::Read(PixelMask &in)
{
	Read((uint32_t&)(in));
}

void BlobReader::Read(Timestamp &in)
{
	Read((uint32_t&)(in));
}

void BlobReader::Read(MajorOpcode &in)
{
	Read((uint8_t&)(in));
}

void BlobReader::Read(ResponseType &in)
{
	Read((uint8_t&)(in));
}

void BlobReader::Read(ErrorCode &in)
{
	Read((uint8_t&)(in));
}

void BlobReader::Read(Xkb::MinorOpcode &in)
{
	Read((uint8_t&)(in));
}

void BlobReader::Read(Glx::MinorOpcode &in)
{
	Read((uint8_t&)(in));
}

void BlobReader::Read(Arc &in)
{
	int16_t angle0;
	int16_t angle1;

	Read(in.Rectangle);
	Read(angle0);
	Read(angle1);

	in.StartAngle = Angle::from_value(angle0);
	in.Length = Angle::from_value(angle1);
}

void BlobReader::Read(Rectangle &in)
{
	Read(in.Point);
	Read(in.Size);
}

void BlobReader::Read(Segment &in)
{
	Read(in.Point0);
	Read(in.Point1);
}

template <typename T>
inline void BlobReader::to_native_inplace(T &x)
{
	conditional_reverse_inplace(x, mEndian, boost::endian::order::native);
}

template <typename T>
inline void BlobReader::ReadImpl(T *result)
{
	ReadImpl(sizeof(T), result);
}

void BlobReader::ReadImpl(size_t size, void *result)
{
	if (mBlob.size() < mIndex + size)
		throw logic_error("Internal Kros Error: Blob Read out of Range");

	memcpy(result, mBlob.data() + mIndex, size);
	mIndex += size;
}

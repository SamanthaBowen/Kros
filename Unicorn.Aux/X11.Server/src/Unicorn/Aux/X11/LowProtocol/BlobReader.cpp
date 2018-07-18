#include "BlobReader.hpp"

using namespace std;
using namespace boost::endian;

using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;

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
		throw logic_error("Internal Unicorn Error: Blob Read out of Range");

	memcpy(result, mBlob.data() + mIndex, size);
	mIndex += size;
}

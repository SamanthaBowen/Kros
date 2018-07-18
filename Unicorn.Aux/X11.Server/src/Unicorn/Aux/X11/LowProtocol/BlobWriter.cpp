#include "BlobWriter.hpp"

using namespace std;
using namespace boost::endian;

using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;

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

void BlobWriter::Write(char out)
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

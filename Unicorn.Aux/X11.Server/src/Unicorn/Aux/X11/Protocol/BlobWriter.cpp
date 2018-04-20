#include "MessageWriter.hpp"

using namespace std;
using namespace boost::endian;
using namespace Unicorn::Aux::X11::Protocol;

MessageWriter::MessageWriter(boost::endian::order endian) :
	mEndian(endian)
{
}

Message MessageWriter::Build()
{
	vector<char> dataToMove;
	swap(dataToMove, mData);

	return Message(move(dataToMove));
}

void MessageWriter::Write(char out)
{
	WriteImpl(&out);
}

void MessageWriter::Write(int8_t out)
{
	WriteImpl(&out);
}

void MessageWriter::Write(int16_t out)
{
	WriteImpl(&out);
	to_channel_inplace(out);
}

void MessageWriter::Write(int32_t out)
{
	WriteImpl(&out);
	to_channel_inplace(out);
}

void MessageWriter::Write(int64_t out)
{
	WriteImpl(&out);
	to_channel_inplace(out);
}

void MessageWriter::Write(uint8_t out)
{
	WriteImpl(&out);
}

void MessageWriter::Write(uint16_t out)
{
	WriteImpl(&out);
	to_channel_inplace(out);
}

void MessageWriter::Write(uint32_t out)
{
	WriteImpl(&out);
	to_channel_inplace(out);
}

void MessageWriter::Write(uint64_t out)
{
	WriteImpl(&out);
	to_channel_inplace(out);
}

void MessageWriter::Write(order out)
{
	switch (out)
	{
		case order::big:
			Write('B');
			return;
		case order::little:
			Write('l');
			return;
	}

	// TODO: Error.
}

template <typename T>
inline void MessageWriter::to_channel_inplace(T &x)
{
	conditional_reverse_inplace(x, boost::endian::order::native, mEndian);
}

template <typename T>
inline void MessageWriter::WriteImpl(const T *result)
{
	WriteImpl(sizeof(T), result);
}

void MessageWriter::WriteImpl(size_t size, const void *result)
{
	mData.insert
	(
		mData.end(),
		reinterpret_cast<const char *>(result),
		reinterpret_cast<const char *>(result) + size
	);
}

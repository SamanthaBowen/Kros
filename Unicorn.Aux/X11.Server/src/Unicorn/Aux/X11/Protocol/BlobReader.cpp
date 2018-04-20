#include "MessageReader.hpp"

#include "Message.hpp"

using namespace std;
using namespace boost::endian;
using namespace Unicorn::Aux::X11::Protocol;

MessageReader::MessageReader(Message message, boost::endian::order endian) :
	mData(move(message.mData)),
	mEndian(endian),
	mIndex(0)
{
}

void MessageReader::Read(char &in)
{
	ReadImpl(&in);
}

void MessageReader::Read(int8_t &in)
{
	ReadImpl(&in);
}

void MessageReader::Read(int16_t &in)
{
	ReadImpl(&in);
	to_native_inplace(in);
}

void MessageReader::Read(int32_t &in)
{
	ReadImpl(&in);
	to_native_inplace(in);
}

void MessageReader::Read(int64_t &in)
{
	ReadImpl(&in);
	to_native_inplace(in);
}

void MessageReader::Read(uint8_t &in)
{
	ReadImpl(&in);
}

void MessageReader::Read(uint16_t &in)
{
	ReadImpl(&in);
	to_native_inplace(in);
}

void MessageReader::Read(uint32_t &in)
{
	ReadImpl(&in);
	to_native_inplace(in);
}

void MessageReader::Read(uint64_t &in)
{
	ReadImpl(&in);
	to_native_inplace(in);
}

void MessageReader::Read(order &in)
{
	char order;

	Read(order);

	switch (order)
	{
		case 'B':
			in = order::big;
			break;
		case 'l':
			in = order::little;
			break;
		default:
			in = order::native;
			break;
	}
}

template <typename T>
inline void MessageReader::to_native_inplace(T &x)
{
	conditional_reverse_inplace(x, mEndian, boost::endian::order::native);
}

template <typename T>
inline void MessageReader::ReadImpl(T *result)
{
	ReadImpl(sizeof(T), result);
}

void MessageReader::ReadImpl(size_t size, void *result)
{
	if (mData.size() < mIndex + size)
		throw logic_error("Internal Unicorn Error: Message Read out of Range");

	memcpy(result, mData.data() + mIndex, size);
	mIndex += size;
}

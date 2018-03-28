#include "Channel.hpp"

#include "SetupHandler.hpp"

using namespace std;
using namespace boost::endian;
using namespace Unicorn::Aux::X11;

Channel::Channel
(
	function<void(void *buf, size_t size)> read,
	function<void(const void *buf, size_t size)> write
) :
	mRead(move(read)),
	mWrite(move(write)),
	mByteOrder(order::native)
{
}

// Note: sizeof(x) where x is a reference to T should be equal to sizeof(T).

void Channel::ReceiveExtra(size_t &additionalBytesLeft, unique_ptr<char[]> &extra)
{
	size_t length = additionalBytesLeft;

	extra = unique_ptr<char[]>(new char[length]);

	mRead(extra.get(), length);
	additionalBytesLeft = 0;
}

void Channel::SendExtra(size_t &additionalBytesLeft, const unique_ptr<char[]> &extra)
{
	size_t length = additionalBytesLeft;

	mWrite(extra.get(), length);
	additionalBytesLeft = 0;
}

SetupRequest Channel::ReceiveSetup()
{
	SetupRequest in;

	ReceiveBasic(in.mData.ByteOrder);
	mByteOrder = in.mData.ByteOrder;

	auto authProtocol = List<string, uint16_t>(in.mData.AuthenticationProtocol);
	auto authData = List<string, uint16_t>(in.mData.AuthenticationData);

	ReceiveBasic
	(
		in.mData.Pad0,
		in.mData.Version.Major,
		in.mData.Version.Minor,
		authProtocol,
		authData,
		in.mData.Pad1
	);

	size_t additionalBytesLeft = in.GetAdditionalBytes();
	ReceiveAdditional
	(
		additionalBytesLeft,
		in.mData.ByteOrder,
		in.mData.Pad0,
		in.mData.Version.Major,
		in.mData.Version.Minor,
		authProtocol,
		authData,
		in.mData.Pad1
	);

	ReceiveExtra(additionalBytesLeft, in.mData.Extra);

	return in;
}

void Channel::SendSetup(const SetupRequest &out)
{
	mByteOrder = out.mData.ByteOrder;

	Send
	(
		out.GetAdditionalBytes(),
		out.mData.Extra,
		out.mData.ByteOrder,
		out.mData.Pad0,
		out.mData.Version.Major,
		out.mData.Version.Minor,
		List<const string, uint16_t>(out.mData.AuthenticationProtocol),
		List<const string, uint16_t>(out.mData.AuthenticationData),
		out.mData.Pad1
	);
}

void Channel::ReceiveBasic(char &in)
{
	mRead(&in, sizeof(in));
}

void Channel::ReceiveBasic(int8_t &in)
{
	mRead(&in, sizeof(in));
}

void Channel::ReceiveBasic(int16_t &in)
{
	mRead(&in, sizeof(in));
	to_native_inplace(in);
}

void Channel::ReceiveBasic(int32_t &in)
{
	mRead(&in, sizeof(in));
	to_native_inplace(in);
}

void Channel::ReceiveBasic(int64_t &in)
{
	mRead(&in, sizeof(in));
	to_native_inplace(in);
}

void Channel::ReceiveBasic(uint8_t &in)
{
	mRead(&in, sizeof(in));
}

void Channel::ReceiveBasic(uint16_t &in)
{
	mRead(&in, sizeof(in));
	to_native_inplace(in);
}

void Channel::ReceiveBasic(uint32_t &in)
{
	mRead(&in, sizeof(in));
	to_native_inplace(in);
}

void Channel::ReceiveBasic(uint64_t &in)
{
	mRead(&in, sizeof(in));
	to_native_inplace(in);
}

void Channel::ReceiveBasic(order &in)
{
	char order;

	ReceiveBasic(order);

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

void Channel::ReceiveAdditional(size_t &additonalBytesLeft, char &in) {}
void Channel::ReceiveAdditional(size_t &additonalBytesLeft, int8_t &in) {}
void Channel::ReceiveAdditional(size_t &additonalBytesLeft, int16_t &in) {}
void Channel::ReceiveAdditional(size_t &additonalBytesLeft, int32_t &in) {}
void Channel::ReceiveAdditional(size_t &additonalBytesLeft, int64_t &in) {}
void Channel::ReceiveAdditional(size_t &additonalBytesLeft, uint8_t &in) {}
void Channel::ReceiveAdditional(size_t &additonalBytesLeft, uint16_t &in) {}
void Channel::ReceiveAdditional(size_t &additonalBytesLeft, uint32_t &in) {}
void Channel::ReceiveAdditional(size_t &additonalBytesLeft, uint64_t &in) {}
void Channel::ReceiveAdditional(size_t &additonalBytesLeft, order &in) {}

void Channel::SendBasic(char out)
{
	mWrite(&out, sizeof(out));
}

void Channel::SendBasic(int8_t out)
{
	mWrite(&out, sizeof(out));
}

void Channel::SendBasic(int16_t out)
{
	to_channel_inplace(out);
	mWrite(&out, sizeof(out));
}

void Channel::SendBasic(int32_t out)
{
	to_channel_inplace(out);
	mWrite(&out, sizeof(out));
}

void Channel::SendBasic(int64_t out)
{
	to_channel_inplace(out);
	mWrite(&out, sizeof(out));
}

void Channel::SendBasic(uint8_t out)
{
	mWrite(&out, sizeof(out));
}

void Channel::SendBasic(uint16_t out)
{
	to_channel_inplace(out);
	mWrite(&out, sizeof(out));
}

void Channel::SendBasic(uint32_t out)
{
	to_channel_inplace(out);
	mWrite(&out, sizeof(out));
}

void Channel::SendBasic(uint64_t out)
{
	to_channel_inplace(out);
	mWrite(&out, sizeof(out));
}

void Channel::SendBasic(order out)
{
	switch (out)
	{
		case order::big:
			SendBasic('B');
			return;
		case order::little:
			SendBasic('l');
			return;
	}

	// TODO: Error if default.
}

void Channel::SendAdditional(size_t &additionalBytesLeft, char out) {}
void Channel::SendAdditional(size_t &additionalBytesLeft, int8_t out) {}
void Channel::SendAdditional(size_t &additionalBytesLeft, int16_t out) {}
void Channel::SendAdditional(size_t &additionalBytesLeft, int32_t out) {}
void Channel::SendAdditional(size_t &additionalBytesLeft, int64_t out) {}
void Channel::SendAdditional(size_t &additionalBytesLeft, uint8_t out) {}
void Channel::SendAdditional(size_t &additionalBytesLeft, uint16_t out) {}
void Channel::SendAdditional(size_t &additionalBytesLeft, uint32_t out) {}
void Channel::SendAdditional(size_t &additionalBytesLeft, uint64_t out) {}
void Channel::SendAdditional(size_t &additionalBytesLeft, order out) {}

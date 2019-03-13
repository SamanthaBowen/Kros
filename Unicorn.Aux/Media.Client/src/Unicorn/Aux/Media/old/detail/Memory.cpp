#include "Memory.hpp"

#include <Unicorn/Utils/Posix/PosixError.hpp>

using namespace std;
using namespace Unicorn::Utils::Posix;
using namespace Unicorn::Aux::Media::detail;

Memory::Memory() :
	mData(nullptr),
	mSize(0),
	mCustomDeleter()
{
}

Memory::Memory(Memory &&other) :
	mData(exchange(other.mData, nullptr)),
	mSize(exchange(other.mSize, 0)),
	mCustomDeleter(move(other.mCustomDeleter))
{
}

Memory::Memory(void *data, size_t size, Deleter &&deleter) :
	mData((std::byte *)(data)),
	mSize(size),
	mCustomDeleter(move(deleter))
{
}

Memory::Memory(Utils::unique_array<std::byte> &&array)
{
	mSize = array.size();
	mData = array.release();
	mCustomDeleter = nullptr;
}

Memory::~Memory()
{
	if (mData)
	{
		if (mCustomDeleter)
			mCustomDeleter(mData, mSize);
		else
			delete[] mData;
	}
}

Memory &Memory::operator=(Memory &&rhs)
{
	mData = exchange(rhs.mData, nullptr);
	mSize = exchange(rhs.mSize, 0);
	mCustomDeleter = move(rhs.mCustomDeleter);
	return *this;
}

void Memory::initialize(size_t size)
{
	if (mCustomDeleter)
		throw logic_error("Can not use default initialization when custom memory is already being used.");

	if (mSize < size)
	{
		if (mData)
			delete[] mData;

		mData = new byte[size];
		mSize = size;
	}
}

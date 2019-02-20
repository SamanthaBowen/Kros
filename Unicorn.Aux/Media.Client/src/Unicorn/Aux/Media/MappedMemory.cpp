#include "MappedMemory.hpp"

#include <Unicorn/Utils/Posix/PosixError.hpp>
#include <sys/mman.h>

using namespace std;
using namespace Unicorn::Utils::Posix;
using namespace Unicorn::Aux::Media;

MappedMemory::MappedMemory() :
	mData(nullptr),
	mSize(0)
{
}

MappedMemory::MappedMemory(MappedMemory &&other) :
	mData(exchange(other.mData, nullptr)),
	mSize(exchange(other.mSize, 0))
{
}

MappedMemory::MappedMemory(void *data, size_t size) :
	mData((std::byte *)(data)),
	mSize(size)
{
}

MappedMemory::~MappedMemory()
{
	if (mData != nullptr)
		check(munmap(mData, mSize));
}

MappedMemory &MappedMemory::operator=(MappedMemory &&rhs)
{
	mData = exchange(rhs.mData, nullptr);
	mSize = exchange(rhs.mSize, 0);
	return *this;
}

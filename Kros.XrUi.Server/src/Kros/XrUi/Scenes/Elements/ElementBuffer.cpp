#include "ElementBuffer.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::XrUi::Scenes;

ElementBuffer::ElementBuffer(ElementFormat elementFormat, size_t elementCount) :
	mElementFormat(move(elementFormat)),
	mElementCount(elementCount),
	mData(make_unique<byte[]>(mElementFormat.GetSize() * mElementCount))
{
}

ElementReference ElementBuffer::at(size_t i)
{
	return ElementReference(GetElementPointer(i), GetElementFormat());
}

ElementFormat ElementBuffer::GetElementFormat() const
{
	return mElementFormat;
}

size_t ElementBuffer::GetSize() const
{
	return mElementFormat.GetSize() * mElementCount;
}

std::byte* ElementBuffer::GetData()
{
	return mData.get();
}

const std::byte* ElementBuffer::GetData() const
{
	return mData.get();
}

size_t ElementBuffer::GetElementCount() const
{
	return mElementCount;
}

byte* ElementBuffer::GetElementPointer(size_t i)
{
	return &mData[i * mElementFormat.GetSize()];
}

const byte* ElementBuffer::GetElementPointer(size_t i) const
{
	return &mData[i * mElementFormat.GetSize()];
}

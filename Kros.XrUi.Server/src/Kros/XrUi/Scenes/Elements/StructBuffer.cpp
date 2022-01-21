#include "StructBuffer.hpp"

#include <Kros/Utils/Math/Functions.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Math;
using namespace Kros::XrUi::Scenes;

StructBuffer::StructBuffer(StructFormat elementFormat, size_t elementCount) :
	mElementFormat(move(elementFormat)),
	mElementCount(elementCount),
	mData(make_unique<byte[]>(mElementFormat.GetSizeInBytes() * mElementCount))
{
}

ConstElementReference StructBuffer::at(size_t i) const
{
	// TODO: Check bounds.
	return ConstElementReference(GetElementPointer(i), GetElementFormat());
}

ElementReference StructBuffer::at(size_t i)
{
	// TODO: Check bounds.
	return ElementReference(GetElementPointer(i), GetElementFormat());
}

StructBuffer::const_iterator StructBuffer::begin() const
{
	return const_iterator(this, 0);
}

StructBuffer::const_iterator StructBuffer::end() const
{
	return const_iterator(this, mElementCount);
}

StructFormat StructBuffer::GetElementFormat() const
{
	return mElementFormat;
}

size_t StructBuffer::GetSize() const
{
	return mElementFormat.GetSize() * mElementCount;
}

std::byte* StructBuffer::GetData()
{
	return mData.get();
}

const std::byte* StructBuffer::GetData() const
{
	return mData.get();
}

size_t StructBuffer::GetElementCount() const
{
	return mElementCount;
}

byte* StructBuffer::GetElementPointer(size_t i)
{
	return &mData[i * mElementFormat.GetSizeInBytes()];
}

const byte* StructBuffer::GetElementPointer(size_t i) const
{
	return &mData[i * mElementFormat.GetSizeInBytes()];
}

array_view<const byte> StructBuffer::GetBytes() const
{
	return array_view<const byte>(GetData(), GetSize());
}

StructBuffer&& StructBuffer::Reinterpret(StructFormat elementFormat) &&
{
	if (mElementFormat.GetSize() != elementFormat.GetSize())
		throw invalid_argument("Reinterpreted format must be the same size as original.");

	mElementFormat = move(elementFormat);
	return move(*this);
}

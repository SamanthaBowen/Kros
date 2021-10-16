#include "TriangleList.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;

TriangleList::TriangleList(StructBuffer pointBuffer) :
	mPoints(move(pointBuffer))
{
}

TriangleList::TriangleList(StructFormat pointFormat, size_t triangleCount) :
	mPoints(pointFormat, triangleCount * 3)
{
}

StructFormat TriangleList::GetPointFormat() const
{
	return mPoints.GetElementFormat();
}

size_t TriangleList::GetPointCount() const
{
	return mPoints.GetElementCount();
}

size_t TriangleList::GetCount() const
{
	return GetPointCount() / 3;
}

const StructBuffer& TriangleList::GetPointBuffer() const&
{
	return mPoints;
}

StructBuffer& TriangleList::GetPointBuffer() &
{
	return mPoints;
}

StructBuffer&& TriangleList::GetPointBuffer() &&
{
	return move(mPoints);
}

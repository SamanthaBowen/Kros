#include "LineList.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;

LineList::LineList(StructBuffer pointBuffer) :
	mPoints(move(pointBuffer))
{
}

LineList::LineList(StructFormat pointFormat, size_t lineCount) :
	mPoints(pointFormat, lineCount * 2)
{
}

StructFormat LineList::GetPointFormat() const
{
	return mPoints.GetElementFormat();
}

size_t LineList::GetPointCount() const
{
	return mPoints.GetElementCount();
}

size_t LineList::GetCount() const
{
	return GetPointCount() / 2;
}

const StructBuffer& LineList::GetPointBuffer() const&
{
	return mPoints;
}

StructBuffer& LineList::GetPointBuffer() &
{
	return mPoints;
}

StructBuffer&& LineList::GetPointBuffer() &&
{
	return move(mPoints);
}

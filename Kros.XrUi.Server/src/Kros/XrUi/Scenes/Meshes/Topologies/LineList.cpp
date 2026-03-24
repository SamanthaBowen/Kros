/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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

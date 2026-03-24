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

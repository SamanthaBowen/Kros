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

#include "Image.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Video;

using boost::flyweight;

Image::Plane::Plane(const Plane& other) :
	Buffer(other.Buffer.size())
{
	copy(other.Buffer.data(), other.Buffer.data() + Buffer.size(), Buffer.data());
}

Image::Plane::Plane(Plane&& other) :
	Buffer(move(other.Buffer))
{
}

Image::Plane::Plane(const ImageFormat::PlaneFormat& format) :
	Buffer(0)
{
}

Image::Plane& Image::Plane::operator =(const Plane& rhs)
{
	Buffer = rhs.Buffer;
	return *this;
}

Image::Plane& Image::Plane::operator =(Plane&& rhs)
{
	Buffer = move(rhs.Buffer);
	return *this;
}

Image::Image(flyweight<ImageFormat> format) :
	mFormat(move(format))
{
	const auto& planeFormats = mFormat.get().GetPlanes();

	mPlanes.reserve(planeFormats.size());

	for (const auto& planeFormat : planeFormats)
		mPlanes.emplace_back(planeFormat);
}

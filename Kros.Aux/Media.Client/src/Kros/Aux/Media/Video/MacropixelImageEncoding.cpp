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

#include "MacropixelImageEncoding.hpp"

#include <opencv2/core/hal/interface.h>

using namespace std;
using namespace Kros::Aux::Media::Video;

int MacropixelImageEncodingInfo::GetOpencvMatType() const
{
	switch (mEncoding)
	{
		// Red, Green, and Blue bytes
		case MacropixelImageEncoding::B8G8R8:
		case MacropixelImageEncoding::R8G8B8:
			return CV_8UC3;
			break;

		// Red, Green, Blue, and Alpha bytes
		case MacropixelImageEncoding::B8G8R8A8:
		case MacropixelImageEncoding::R8G8B8A8:
		case MacropixelImageEncoding::A8R8G8B8:
			return CV_8UC4;
			break;

		// U, Y; or V, Y bytes
		case MacropixelImageEncoding::UYVY:
		case MacropixelImageEncoding::YUYV:
			return CV_8UC2;
			break;
	}
}

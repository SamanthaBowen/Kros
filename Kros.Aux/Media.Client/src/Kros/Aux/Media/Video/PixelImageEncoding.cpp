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

#include "PixelImageEncoding.hpp"

#include <opencv2/core/hal/interface.h>

using namespace std;
using namespace Kros::Aux::Media::Video;

int PixelImageEncodingInfo::GetOpencvMatType() const
{
	switch (mEncoding)
	{
		// Red, Green, and Blue bytes
		case PixelImageEncoding::B8G8R8:
		case PixelImageEncoding::R8G8B8:
			return CV_8UC3;
			break;

		// Red, Green, Blue, and Alpha bytes
		case PixelImageEncoding::B8G8R8A8:
		case PixelImageEncoding::R8G8B8A8:
		case PixelImageEncoding::A8R8G8B8:
			return CV_8UC4;
			break;
	}
}

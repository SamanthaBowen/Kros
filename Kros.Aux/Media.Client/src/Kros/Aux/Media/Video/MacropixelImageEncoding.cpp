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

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

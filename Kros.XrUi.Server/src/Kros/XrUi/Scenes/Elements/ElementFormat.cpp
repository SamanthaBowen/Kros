#include "ElementFormat.hpp"

using namespace std;
using namespace Kros::Aux::Media::Video;
using namespace Kros::XrUi::Scenes;

inline ElementFormat::operator PixelImageEncoding() const
{
	return PixelImageEncoding(std::get<StructFormat>(*this));
}

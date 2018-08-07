#include "Pixmap.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;

Pixmap::Pixmap
(
	uint32_t id,
	Size size,
	uint8_t depth
) :
	Drawable(id, size, depth)
{
}

Pixmap::Pixmap(uint32_t id, const Pixmap &copyFrom) :
	Drawable(id, copyFrom.GetSize(), copyFrom.GetDepth())
{
}

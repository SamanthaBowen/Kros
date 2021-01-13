#include "Drawable.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;

Drawable::Drawable
(
	uint32_t id,
	Size size,
	uint8_t depth
) :
	Resource(id),
	mSize(size),
	mDepth(depth)
{
}

void Drawable::SetSize(Size size)
{
	mSize = size;
}

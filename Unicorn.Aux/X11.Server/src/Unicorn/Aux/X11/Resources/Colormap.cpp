#include "Colormap.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;

Colormap::Colormap(uint32_t id, Screen *screen, Visual *visual) :
	Resource(id),
	mScreen(screen),
	mVisual(visual)
{
}

Colormap::Colormap(uint32_t id, const Colormap &copyFrom) :
	Resource(id),
	mScreen(copyFrom.mScreen),
	mVisual(copyFrom.mVisual)
{
}

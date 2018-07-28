#include "Window.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;

Window::Window
(
	uint32_t id,
	WindowClass class_,
	Window *parent,
	Visual *visual,
	Point point,
	Size size,
	uint16_t borderThickness,
	uint8_t depth
) :
	Drawable(id, size, depth),
	mParent(parent),
	mClass(class_),
	mVisual(visual),
	mPoint(point),
	mBorderThickness(borderThickness)
{
}

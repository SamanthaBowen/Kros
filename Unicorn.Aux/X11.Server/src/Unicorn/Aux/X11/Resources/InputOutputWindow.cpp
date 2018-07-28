#include "InputOutputWindow.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;

InputOutputWindow::InputOutputWindow
(
	uint32_t id,
	InputOutputWindow *parent,
	Visual *visual,
	Point point,
	Size size,
	uint16_t borderThickness,
	uint8_t depth
) :
	Window
	(
		id,
		WindowClass::InputOutput,
		parent,
		visual,
		point,
		size,
		borderThickness,
		depth
	)
{
}

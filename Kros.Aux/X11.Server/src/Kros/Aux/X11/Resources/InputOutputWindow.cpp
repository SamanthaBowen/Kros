#include "InputOutputWindow.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;

InputOutputWindow::InputOutputWindow
(
	Server *server,
	uint32_t id,
	Screen *rootScreen,
	Visual *visual,
	Point point,
	Size size,
	uint16_t borderThickness,
	uint8_t depth,
	const WindowOptions &options
) :
	Window
	(
		server,
		id,
		WindowClass::InputOutput,
		rootScreen,
		visual,
		point,
		size,
		borderThickness,
		depth,
		options
	)
{
}

InputOutputWindow::InputOutputWindow
(
	Server *server,
	uint32_t id,
	InputOutputWindow *parent,
	Visual *visual,
	Point point,
	Size size,
	uint16_t borderThickness,
	uint8_t depth,
	const WindowOptions &options
) :
	Window
	(
		server,
		id,
		WindowClass::InputOutput,
		parent,
		visual,
		point,
		size,
		borderThickness,
		depth,
		options
	)
{
}

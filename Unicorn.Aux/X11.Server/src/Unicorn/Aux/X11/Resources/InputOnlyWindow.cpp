#include "InputOnlyWindow.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;

InputOnlyWindow::InputOnlyWindow
(
	Server *server,
	uint32_t id,
	Window *parent,
	Visual *visual,
	Point point,
	Size size,
	const WindowOptions &options
) :
	Window
	(
		server,
		id,
		WindowClass::InputOnly,
		parent,
		visual,
		point,
		size,
		0,
		0,
		// TODO: Check if options are legal for InputOnly
		options
	)
{
}

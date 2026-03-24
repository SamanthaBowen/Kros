/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "InputOnlyWindow.hpp"

using namespace std;
using namespace Kros::Aux::X11;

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

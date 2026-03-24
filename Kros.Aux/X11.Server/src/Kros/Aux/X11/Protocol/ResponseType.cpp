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

#include "ResponseType.hpp"

using namespace std;
using namespace Kros::Aux;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::Protocol;

string Protocol::to_string(ResponseType obj)
{
	switch (obj)
	{
		case ResponseType::Error:
			return "Error";
		case ResponseType::Reply:
			return "Reply";
		case ResponseType::KeyPress:
			return "KeyPress";
		case ResponseType::KeyRelease:
			return "KeyRelease";
		case ResponseType::ButtonPress:
			return "ButtonPress";
		case ResponseType::ButtonRelease:
			return "ButtonRelease";
		case ResponseType::MotionNotify:
			return "MotionNotify";
		case ResponseType::EnterNotify:
			return "EnterNotify";
		case ResponseType::LeaveNotify:
			return "LeaveNotify";
		case ResponseType::FocusIn:
			return "FocusIn";
		case ResponseType::FocusOut:
			return "FocusOut";
		case ResponseType::KeymapNotify:
			return "KeymapNotify";
		case ResponseType::Expose:
			return "Expose";
		case ResponseType::GraphicsExposure:
			return "GraphicsExposure";
		case ResponseType::NoExposure:
			return "NoExposure";
		case ResponseType::VisibilityNotify:
			return "VisibilityNotify";
		case ResponseType::CreateNotify:
			return "CreateNotify";
		case ResponseType::DestroyNotify:
			return "DestroyNotify";
		case ResponseType::UnmapNotify:
			return "UnmapNotify";
		case ResponseType::MapNotify:
			return "MapNotify";
		case ResponseType::MapRequest:
			return "MapRequest";
		case ResponseType::ReparentNotify:
			return "ReparentNotify";
		case ResponseType::ConfigureNotify:
			return "ConfigureNotify";
		case ResponseType::ConfigureRequest:
			return "ConfigureRequest";
		case ResponseType::GravityNotify:
			return "GravityNotify";
		case ResponseType::ResizeRequest:
			return "ResizeRequest";
		case ResponseType::CirculateNotify:
			return "CirculateNotify";
		case ResponseType::CirculateRequest:
			return "CirculateRequest";
		case ResponseType::PropertyNotify:
			return "PropertyNotify";
		case ResponseType::SelectionClear:
			return "SelectionClear";
		case ResponseType::SelectionRequest:
			return "SelectionRequest";
		case ResponseType::SelectionNotify:
			return "SelectionNotify";
		case ResponseType::ColormapNotify:
			return "ColormapNotify";
		case ResponseType::ClientMessage:
			return "ClientMessage";
		case ResponseType::MappingNotify:
			return "MappingNotify";
		case ResponseType::GeGeneric:
			return "GeGeneric";
	}

	if ((64 <= uint8_t(obj)) && (uint8_t(obj) <= 127))
		return "Extension(" + std::to_string(int(obj)) + ")";
	else
		return "Unknown(" + std::to_string(int(obj)) + ")";
}

#include "MajorOpcode.hpp"

using namespace std;
using namespace Unicorn::Aux;
using namespace Unicorn::Aux::X11;

string X11::to_string(MajorOpcode obj)
{
	switch (obj)
	{
		case MajorOpcode::CreateWindow:
			return "CreateWindow";
		case MajorOpcode::ChangeWindowAttributes:
			return "ChangeWindowAttributes";
		case MajorOpcode::GetWindowAttributes:
			return "GetWindowAttributes";
		case MajorOpcode::DestroyWindow:
			return "DestroyWindow";
		case MajorOpcode::DestroySubwindows:
			return "DestroySubwindows";
		case MajorOpcode::ChangeSaveSet:
			return "ChangeSaveSet";
		case MajorOpcode::ReparentWindow:
			return "ReparentWindow";
		case MajorOpcode::MapWindow:
			return "MapWindow";
		case MajorOpcode::MapSubwindows:
			return "MapSubwindows";
		case MajorOpcode::UnmapWindow:
			return "UnmapWindow";
		case MajorOpcode::UnmapSubwindows:
			return "UnmapSubwindows";
		case MajorOpcode::ConfigureWindow:
			return "ConfigureWindow";
		case MajorOpcode::CirculateWindow:
			return "CirculateWindow";
		case MajorOpcode::GetGeometry:
			return "GetGeometry";
		case MajorOpcode::QueryTree:
			return "QueryTree";

		case MajorOpcode::InternAtom:
			return "InternAtom";
		case MajorOpcode::GetAtomName:
			return "GetAtomName";

		case MajorOpcode::ChangeProperty:
			return "ChangeProperty";
		case MajorOpcode::DeleteProperty:
			return "DeleteProperty";
		case MajorOpcode::GetProperty:
			return "GetProperty";
		case MajorOpcode::ListProperties:
			return "ListProperties";

		case MajorOpcode::SetSelectionOwner:
			return "SetSelectionOwner";
		case MajorOpcode::GetSelectionOwner:
			return "GetSelectionOwner";
		case MajorOpcode::ConvertSelection:
			return "ConvertSelection";

		case MajorOpcode::SendEvent:
			return "SendEvent";

		case MajorOpcode::GrabPointer:
			return "GrabPointer";
		case MajorOpcode::UngrabPointer:
			return "UngrabPointer";
		case MajorOpcode::GrabButton:
			return "GrabButton";
		case MajorOpcode::UngrabButton:
			return "UngrabButton";
		case MajorOpcode::ChangeActivePointerGrab:
			return "ChangeActivePointerGrab";

		case MajorOpcode::GrabKeyboard:
			return "GrabKeyboard";
		case MajorOpcode::UngrabKeyboard:
			return "UngrabKeyboard";
		case MajorOpcode::GrabKey:
			return "GrabKey";
		case MajorOpcode::UngrabKey:
			return "UngrabKey";

		case MajorOpcode::QueryExtension:
			return "QueryExtension";

		case MajorOpcode::NoOperation:
			return "NoOperation";
		default:
			if (uint8_t(obj) <= 127)
				return "Unknown(" + std::to_string(int(obj)) + ")";
			else
				return "Extension(" + std::to_string(int(obj)) + ")";
	}
}

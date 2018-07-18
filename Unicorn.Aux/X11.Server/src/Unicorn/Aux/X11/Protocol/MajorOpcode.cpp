#include "MajorOpcode.hpp"

using namespace std;
using namespace Unicorn::Aux;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

string Protocol::to_string(MajorOpcode obj)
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

		case MajorOpcode::AllowEvents:
			return "AllowEvents";
		case MajorOpcode::GrabServer:
			return "GrabServer";
		case MajorOpcode::UngrabServer:
			return "UngrabServer";

		case MajorOpcode::QueryPointer:
			return "QueryPointer";
		case MajorOpcode::GetMotionEvents:
			return "GetMotionEvents";

		case MajorOpcode::TranslateCoordinates:
			return "TranslateCoordinates";

		case MajorOpcode::WarpPointer:
			return "WarpPointer";

		case MajorOpcode::SetInputFocus:
			return "SetInputFocus";
		case MajorOpcode::GetInputFocus:
			return "GetInputFocus";

		case MajorOpcode::QueryKeymap:
			return "QueryKeymap";

		case MajorOpcode::OpenFont:
			return "OpenFont";
		case MajorOpcode::CloseFont:
			return "CloseFont";
		case MajorOpcode::QueryFont:
			return "QueryFont";
		case MajorOpcode::QueryTextExtents:
			return "QueryTextExtents";
		case MajorOpcode::ListFonts:
			return "ListFonts";
		case MajorOpcode::ListFontsWithInfo:
			return "ListFontsWithInfo";
		case MajorOpcode::SetFontPath:
			return "SetFontPath";
		case MajorOpcode::GetFontPath:
			return "GetFontPath";

		case MajorOpcode::CreatePixmap:
			return "CreatePixmap";
		case MajorOpcode::FreePixmap:
			return "FreePixmap";

		case MajorOpcode::CreateGC:
			return "CreateGC";
		case MajorOpcode::ChangeGC:
			return "ChangeGC";
		case MajorOpcode::CopyGC:
			return "CopyGC";
		case MajorOpcode::SetDashes:
			return "SetDashes";
		case MajorOpcode::SetClipRectangles:
			return "SetClipRectangles";
		case MajorOpcode::FreeGC:
			return "FreeGC";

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

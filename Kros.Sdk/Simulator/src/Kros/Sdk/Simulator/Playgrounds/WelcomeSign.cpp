#include "WelcomeSign.hpp"

using namespace std;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::XrUi::Tests;

WelcomeSign::WelcomeSign() :
	Label
	(
		"Welcome Sign",
		u8"Welcome to the Kros XR UI Simulator!" u8"\n"
		u8"\n"
		u8"The colored cube attached to your normal cursor is a 3D cursor that" u8"\n"
		u8"can simulate VR gestures." u8"\n"
		u8"\n"
		u8"      Hold Right Shift + Mouse Move: Rotate Self" u8"\n"
		u8"                       Num Pad ↑←↓→: Move Self" u8"\n"
		u8"Hold Left Mouse Button + Mouse Move: Grab and Drag Movable Widget" u8"\n"
		u8"                 Right Mouse Button: Place/Remove Second" u8"\n"
		u8"                                     Stationary Grab" u8"\n"
		u8"                Middle Mouse Button: Enable/Disable Pushing" u8"\n"
		u8"                                     with 3D Cursor" u8"\n"
		u8"                 Mouse Scroll Wheel: Move 3D Cursor    " u8"\n"
		u8"                                     Forwards/Backwards" u8"\n"
		u8"                               ↑←↓→: Move Text Caret" u8"\n"
		u8"                           Ctrl + T: Enable/Disable Touch" u8"\n"
		u8"                                     Gesture" u8"\n"
		u8"                           Ctrl + P: Place Human Dummy at" u8"\n"
		u8"                                     Current Location"
	)
{
	SetAlignment(Layout::Alignment::TextStartCenter);
}

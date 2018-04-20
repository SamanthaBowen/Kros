#include "VirtualKeyboard.hpp"

#include "detail/Key.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Input::detail;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Xr::Input;

VirtualKeyboard::VirtualKeyboard() :
	WrapperWidget("Unnamed Virtual Keyboard", ContentDirection::Next)
{
	auto secAlpha = mInnerWidget->AddWidget(yield_shared(new LinearPanel(ContentDirection::NextLine)));

	auto rowF = secAlpha->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowF->AddWidget(yield_shared(new Key("\u238B", "Esc")));
	rowF->AddWidget(yield_shared(new Key("F1")));
	rowF->AddWidget(yield_shared(new Key("F2")));
	rowF->AddWidget(yield_shared(new Key("F3")));
	rowF->AddWidget(yield_shared(new Key("F4")));
	rowF->AddWidget(yield_shared(new Key("F5")));
	rowF->AddWidget(yield_shared(new Key("F6")));
	rowF->AddWidget(yield_shared(new Key("F7")));
	rowF->AddWidget(yield_shared(new Key("F8")));
	rowF->AddWidget(yield_shared(new Key("F9")));
	rowF->AddWidget(yield_shared(new Key("F10")));
	rowF->AddWidget(yield_shared(new Key("F11")));
	rowF->AddWidget(yield_shared(new Key("F12")));

	auto rowN = secAlpha->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowN->AddWidget(yield_shared(new Key("`", "~")));
	rowN->AddWidget(yield_shared(new Key("1", "!")));
	rowN->AddWidget(yield_shared(new Key("2", "@")));
	rowN->AddWidget(yield_shared(new Key("3", "#")));
	rowN->AddWidget(yield_shared(new Key("4", "$")));
	rowN->AddWidget(yield_shared(new Key("5", "%")));
	rowN->AddWidget(yield_shared(new Key("6", "^")));
	rowN->AddWidget(yield_shared(new Key("7", "&")));
	rowN->AddWidget(yield_shared(new Key("8", "*")));
	rowN->AddWidget(yield_shared(new Key("9", "(")));
	rowN->AddWidget(yield_shared(new Key("0", ")")));
	rowN->AddWidget(yield_shared(new Key("-", "_")));
	rowN->AddWidget(yield_shared(new Key("=", "+")));
	rowN->AddWidget(yield_shared(new Key("\u232B", "Backspace")));

	auto rowTqp = secAlpha->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowTqp->AddWidget(yield_shared(new Key("\u21B9", "Tab")));
	rowTqp->AddWidget(yield_shared(new Key("q")));
	rowTqp->AddWidget(yield_shared(new Key("w")));
	rowTqp->AddWidget(yield_shared(new Key("e")));
	rowTqp->AddWidget(yield_shared(new Key("r")));
	rowTqp->AddWidget(yield_shared(new Key("t")));
	rowTqp->AddWidget(yield_shared(new Key("y")));
	rowTqp->AddWidget(yield_shared(new Key("u")));
	rowTqp->AddWidget(yield_shared(new Key("i")));
	rowTqp->AddWidget(yield_shared(new Key("o")));
	rowTqp->AddWidget(yield_shared(new Key("p")));
	rowTqp->AddWidget(yield_shared(new Key("[", "{")));
	rowTqp->AddWidget(yield_shared(new Key("]", "}")));
	rowTqp->AddWidget(yield_shared(new Key("\\", "|")));

	auto rowCal = secAlpha->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowCal->AddWidget(yield_shared(new Key("\u21EA", "Caps Lock")));
	rowCal->AddWidget(yield_shared(new Key("a")));
	rowCal->AddWidget(yield_shared(new Key("s")));
	rowCal->AddWidget(yield_shared(new Key("d")));
	rowCal->AddWidget(yield_shared(new Key("f")));
	rowCal->AddWidget(yield_shared(new Key("g")));
	rowCal->AddWidget(yield_shared(new Key("h")));
	rowCal->AddWidget(yield_shared(new Key("j")));
	rowCal->AddWidget(yield_shared(new Key("k")));
	rowCal->AddWidget(yield_shared(new Key("l")));
	rowCal->AddWidget(yield_shared(new Key(";", ":")));
	rowCal->AddWidget(yield_shared(new Key("'", "\"")));
	rowCal->AddWidget(yield_shared(new Key("\u21B5", "Enter")));

	auto rowSzm = secAlpha->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowSzm->AddWidget(yield_shared(new Key("\u21E7", "Shift")));
	rowSzm->AddWidget(yield_shared(new Key("z")));
	rowSzm->AddWidget(yield_shared(new Key("x")));
	rowSzm->AddWidget(yield_shared(new Key("c")));
	rowSzm->AddWidget(yield_shared(new Key("v")));
	rowSzm->AddWidget(yield_shared(new Key("b")));
	rowSzm->AddWidget(yield_shared(new Key("n")));
	rowSzm->AddWidget(yield_shared(new Key("m")));
	rowSzm->AddWidget(yield_shared(new Key(",", "<")));
	rowSzm->AddWidget(yield_shared(new Key(".", ">")));
	rowSzm->AddWidget(yield_shared(new Key("/", "?")));
	rowSzm->AddWidget(yield_shared(new Key("\u21E7", "Shift")));

	auto rowCtrl = secAlpha->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowCtrl->AddWidget(yield_shared(new Key("\u2388", "Ctrl")));
	rowCtrl->AddWidget(yield_shared(new Key("\u25C6", "Meta")));
	rowCtrl->AddWidget(yield_shared(new Key("\u2387", "Alt")));
	rowCtrl->AddWidget(yield_shared(new Key(" ")));
	rowCtrl->AddWidget(yield_shared(new Key("\u2387\u2325", "AltGr")));
	rowCtrl->AddWidget(yield_shared(new Key("\u2263", "Menu")));
	rowCtrl->AddWidget(yield_shared(new Key("\u2388", "Ctrl")));

	auto secEdit = mInnerWidget->AddWidget(yield_shared(new LinearPanel(ContentDirection::NextLine)));

	auto rowSys = secEdit->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowSys->AddWidget(yield_shared(new Key("\u2399", "PrntScrn")));
	rowSys->AddWidget(yield_shared(new Key("SysRq")));
	rowSys->AddWidget(yield_shared(new Key("\u2913", "Scroll Lock")));
	rowSys->AddWidget(yield_shared(new Key("Pause/Break")));

	auto rowIhpu = secEdit->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowIhpu->AddWidget(yield_shared(new Key("Insert")));
	rowIhpu->AddWidget(yield_shared(new Key("\u21E4", "Home")));
	rowIhpu->AddWidget(yield_shared(new Key("\u21F1", "PgUp")));

	auto rowDepd = secEdit->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowDepd->AddWidget(yield_shared(new Key("\u2326", "Delete")));
	rowDepd->AddWidget(yield_shared(new Key("\u21E5", "End")));
	rowDepd->AddWidget(yield_shared(new Key("\u21F2", "PgDn")));

	auto rowArrow0 = secEdit->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowArrow0->AddWidget(yield_shared(new Key(" ")));
	rowArrow0->AddWidget(yield_shared(new Key("\u2191")));
	rowArrow0->AddWidget(yield_shared(new Key(" ")));

	auto rowArrow1 = secEdit->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowArrow1->AddWidget(yield_shared(new Key("\u2190")));
	rowArrow1->AddWidget(yield_shared(new Key("\u2193")));
	rowArrow1->AddWidget(yield_shared(new Key("\u2192")));

	auto secNum = mInnerWidget->AddWidget(yield_shared(new LinearPanel(ContentDirection::NextLine)));

	auto rowMedia = secNum->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowMedia->AddWidget(yield_shared(new Key("\U0001F5A9", "Calc")));
	rowMedia->AddWidget(yield_shared(new Key("\u23EE")));
	rowMedia->AddWidget(yield_shared(new Key("\u23EF")));
	rowMedia->AddWidget(yield_shared(new Key("\u23ED")));

	auto rowNumN = secNum->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowNumN->AddWidget(yield_shared(new Key("\u21ED", "Num Lock")));
	rowNumN->AddWidget(yield_shared(new Key("/")));
	rowNumN->AddWidget(yield_shared(new Key("*")));
	rowNumN->AddWidget(yield_shared(new Key("-")));

	auto rowNum79 = secNum->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowNum79->AddWidget(yield_shared(new Key("Home", "7")));
	rowNum79->AddWidget(yield_shared(new Key("\u2191", "8")));
	rowNum79->AddWidget(yield_shared(new Key("PgUp", "9")));
	rowNum79->AddWidget(yield_shared(new Key("+")));

	auto rowNum46 = secNum->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowNum46->AddWidget(yield_shared(new Key("\u2190", "4")));
	rowNum46->AddWidget(yield_shared(new Key("", "5")));
	rowNum46->AddWidget(yield_shared(new Key("\u2192", "6")));

	auto rowNum13 = secNum->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowNum13->AddWidget(yield_shared(new Key("End", "1")));
	rowNum13->AddWidget(yield_shared(new Key("\u2193", "2")));
	rowNum13->AddWidget(yield_shared(new Key("PgDn", "3")));
	rowNum13->AddWidget(yield_shared(new Key("Enter")));

	auto rowNum0 = secNum->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowNum0->AddWidget(yield_shared(new Key("Insert", "0")));
	rowNum0->AddWidget(yield_shared(new Key("Delete", ".")));
}

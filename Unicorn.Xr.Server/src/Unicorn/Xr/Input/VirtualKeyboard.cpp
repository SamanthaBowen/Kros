#include "VirtualKeyboard.hpp"

#include "KeySymbols.hpp"
#include "detail/Key.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

namespace
{
	using KeyButton = Unicorn::Xr::Input::detail::Key;
}

VirtualKeyboard::VirtualKeyboard() :
	WrapperWidget("Unnamed Virtual Keyboard", ContentDirection::Next)
{
	AddKeyIsPressedChangedHandler
	(
		[](auto &&keySymbol, auto &&o, auto &&n)
		{
			if (n)
				cout << "Pressed " << keySymbol.GetName() << " key." << endl;
			else
				cout << "Released " << keySymbol.GetName() << " key." << endl;
		}
	);

	SetupKeyLabels();
	SetupKeys();
}

void VirtualKeyboard::SetupKeyLabels()
{
	CreateKeyLabel(Keys::A, "a");
	CreateKeyLabel(Keys::B, "b");
	CreateKeyLabel(Keys::C, "c");
	CreateKeyLabel(Keys::D, "d");
	CreateKeyLabel(Keys::E, "e");
	CreateKeyLabel(Keys::F, "f");
	CreateKeyLabel(Keys::G, "g");
	CreateKeyLabel(Keys::H, "h");
	CreateKeyLabel(Keys::I, "i");
	CreateKeyLabel(Keys::J, "j");
	CreateKeyLabel(Keys::K, "k");
	CreateKeyLabel(Keys::L, "l");
	CreateKeyLabel(Keys::M, "m");
	CreateKeyLabel(Keys::N, "n");
	CreateKeyLabel(Keys::O, "o");
	CreateKeyLabel(Keys::P, "p");
	CreateKeyLabel(Keys::Q, "q");
	CreateKeyLabel(Keys::R, "r");
	CreateKeyLabel(Keys::S, "s");
	CreateKeyLabel(Keys::T, "t");
	CreateKeyLabel(Keys::U, "u");
	CreateKeyLabel(Keys::V, "v");
	CreateKeyLabel(Keys::W, "w");
	CreateKeyLabel(Keys::X, "x");
	CreateKeyLabel(Keys::Y, "y");
	CreateKeyLabel(Keys::Z, "z");

	CreateKeyLabel(Keys::_0, "0", ")");
	CreateKeyLabel(Keys::_1, "1", "!");
	CreateKeyLabel(Keys::_2, "2", "@");
	CreateKeyLabel(Keys::_3, "3", "#");
	CreateKeyLabel(Keys::_4, "4", "$");
	CreateKeyLabel(Keys::_5, "5", "%");
	CreateKeyLabel(Keys::_6, "6", "^");
	CreateKeyLabel(Keys::_7, "7", "&");
	CreateKeyLabel(Keys::_8, "8", "*");
	CreateKeyLabel(Keys::_9, "9", "(");

	CreateKeyLabel(Keys::Enter, "\u21B5", "Enter");
	CreateKeyLabel(Keys::Escape, "\u238B", "Esc");
	CreateKeyLabel(Keys::Backspace, "\u232B", "Backspace");
	CreateKeyLabel(Keys::Tab, "\u21B9", "Tab");

	CreateKeyLabel(Keys::Space, " ");
	CreateKeyLabel(Keys::Minus, "-", "_");
	CreateKeyLabel(Keys::Equals, "=", "+");
	CreateKeyLabel(Keys::LeftBracket, "[", "{");
	CreateKeyLabel(Keys::RightBracket, "]", "}");
	CreateKeyLabel(Keys::Backslash, "\\", "|");
	CreateKeyLabel(Keys::Semicolon, ";", ":");
	CreateKeyLabel(Keys::Apostrophe, "'", "\"");
	CreateKeyLabel(Keys::GraveAccent, "`", "~");
	CreateKeyLabel(Keys::Comma, ",", "<");
	CreateKeyLabel(Keys::Period, ".", ">");
	CreateKeyLabel(Keys::ForwardSlash, "/", "?");

	CreateKeyLabel(Keys::CapsLock, "\u21EA", "Caps Lock");
	CreateKeyLabel(Keys::F1, "F1");
	CreateKeyLabel(Keys::F2, "F2");
	CreateKeyLabel(Keys::F3, "F3");
	CreateKeyLabel(Keys::F4, "F4");
	CreateKeyLabel(Keys::F5, "F5");
	CreateKeyLabel(Keys::F6, "F6");
	CreateKeyLabel(Keys::F7, "F7");
	CreateKeyLabel(Keys::F8, "F8");
	CreateKeyLabel(Keys::F9, "F9");
	CreateKeyLabel(Keys::F10, "F10");
	CreateKeyLabel(Keys::F11, "F11");
	CreateKeyLabel(Keys::F12, "F12");

	CreateKeyLabel(Keys::PrintScreen, "\u2399", "PrntScrn");
	CreateKeyLabel(Keys::ScrollLock, "\u2913", "Scroll Lock");
	CreateKeyLabel(Keys::PauseBreak, "Pause/Break");

	CreateKeyLabel(Keys::Insert, "Insert");
	CreateKeyLabel(Keys::Home, "\u21E4", "Home");
	CreateKeyLabel(Keys::PageUp, "\u21F1", "PgUp");
	CreateKeyLabel(Keys::Delete, "\u2326", "Delete");
	CreateKeyLabel(Keys::End, "\u21E5", "End");
	CreateKeyLabel(Keys::PageDown, "\u21F2", "PgDn");

	CreateKeyLabel(Keys::ArrowRight, "\u2192");
	CreateKeyLabel(Keys::ArrowLeft, "\u2190");
	CreateKeyLabel(Keys::ArrowDown, "\u2193");
	CreateKeyLabel(Keys::ArrowUp, "\u2191");

	CreateKeyLabel(Keys::NumLock, "\u21ED", "Num Lock");
	CreateKeyLabel(Keys::NumForwardSlash, "/");
	CreateKeyLabel(Keys::NumAstrisk, "*");
	CreateKeyLabel(Keys::NumMinus, "-");
	CreateKeyLabel(Keys::Num7, "Home", "7");
	CreateKeyLabel(Keys::Num8, "\u2191", "8");
	CreateKeyLabel(Keys::Num9, "PgUp", "9");
	CreateKeyLabel(Keys::Num4, "\u2190", "4");
	CreateKeyLabel(Keys::Num5, "", "5");
	CreateKeyLabel(Keys::Num6, "\u2192", "6");
	CreateKeyLabel(Keys::Num1, "End", "1");
	CreateKeyLabel(Keys::Num2, "\u2193", "2");
	CreateKeyLabel(Keys::Num3, "PgDn", "3");
	CreateKeyLabel(Keys::Num0, "Insert", "0");
	CreateKeyLabel(Keys::NumPlus, "+");
	CreateKeyLabel(Keys::NumEnter, "Enter");
	CreateKeyLabel(Keys::NumDot, "Delete", ".");

	//CreateKeyLabel(Keys::VolumeMute, "\U0001F507", "VM");
	//CreateKeyLabel(Keys::VolumeUp, "\U0001F509", "VU");
	//CreateKeyLabel(Keys::VolumeDown, "\U0001F50A", "VD");

	CreateKeyLabel(Keys::LeftControl, "\u2388", "Ctrl");
	CreateKeyLabel(Keys::LeftShift, "\u21E7", "Shift");
	CreateKeyLabel(Keys::LeftAlt, "\u2387", "Alt");
	CreateKeyLabel(Keys::LeftOs, "\u2318", "OS");
	CreateKeyLabel(Keys::RightControl, "\u2388", "Ctrl");
	CreateKeyLabel(Keys::RightShift, "\u21E7", "Shift");
	CreateKeyLabel(Keys::RightAlt, "\u2387\u2325", "AltGr");
	CreateKeyLabel(Keys::RightOs, "\u2318", "OS");
}

void VirtualKeyboard::SetupKeys()
{
	auto secAlpha = mInnerWidget->AddWidget(yield_shared(new LinearPanel(ContentDirection::NextLine)));

	auto rowF = secAlpha->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowF->AddWidget(CreateKey(Keys::Escape));
	rowF->AddWidget(CreateKey(Keys::F1));
	rowF->AddWidget(CreateKey(Keys::F2));
	rowF->AddWidget(CreateKey(Keys::F3));
	rowF->AddWidget(CreateKey(Keys::F4));
	rowF->AddWidget(CreateKey(Keys::F5));
	rowF->AddWidget(CreateKey(Keys::F6));
	rowF->AddWidget(CreateKey(Keys::F7));
	rowF->AddWidget(CreateKey(Keys::F8));
	rowF->AddWidget(CreateKey(Keys::F9));
	rowF->AddWidget(CreateKey(Keys::F10));
	rowF->AddWidget(CreateKey(Keys::F11));
	rowF->AddWidget(CreateKey(Keys::F12));

	auto rowN = secAlpha->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowN->AddWidget(CreateKey(Keys::GraveAccent));
	rowN->AddWidget(CreateKey(Keys::_1));
	rowN->AddWidget(CreateKey(Keys::_2));
	rowN->AddWidget(CreateKey(Keys::_3));
	rowN->AddWidget(CreateKey(Keys::_4));
	rowN->AddWidget(CreateKey(Keys::_5));
	rowN->AddWidget(CreateKey(Keys::_6));
	rowN->AddWidget(CreateKey(Keys::_7));
	rowN->AddWidget(CreateKey(Keys::_8));
	rowN->AddWidget(CreateKey(Keys::_9));
	rowN->AddWidget(CreateKey(Keys::_0));
	rowN->AddWidget(CreateKey(Keys::Minus));
	rowN->AddWidget(CreateKey(Keys::Equals));
	rowN->AddWidget(CreateKey(Keys::Backspace));

	auto rowTqp = secAlpha->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowTqp->AddWidget(CreateKey(Keys::Tab));
	rowTqp->AddWidget(CreateKey(Keys::Q));
	rowTqp->AddWidget(CreateKey(Keys::W));
	rowTqp->AddWidget(CreateKey(Keys::E));
	rowTqp->AddWidget(CreateKey(Keys::R));
	rowTqp->AddWidget(CreateKey(Keys::T));
	rowTqp->AddWidget(CreateKey(Keys::Y));
	rowTqp->AddWidget(CreateKey(Keys::U));
	rowTqp->AddWidget(CreateKey(Keys::I));
	rowTqp->AddWidget(CreateKey(Keys::O));
	rowTqp->AddWidget(CreateKey(Keys::P));
	rowTqp->AddWidget(CreateKey(Keys::LeftBracket));
	rowTqp->AddWidget(CreateKey(Keys::RightBracket));
	rowTqp->AddWidget(CreateKey(Keys::Backslash));

	auto rowCal = secAlpha->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowCal->AddWidget(CreateKey(Keys::CapsLock));
	rowCal->AddWidget(CreateKey(Keys::A));
	rowCal->AddWidget(CreateKey(Keys::S));
	rowCal->AddWidget(CreateKey(Keys::D));
	rowCal->AddWidget(CreateKey(Keys::F));
	rowCal->AddWidget(CreateKey(Keys::G));
	rowCal->AddWidget(CreateKey(Keys::H));
	rowCal->AddWidget(CreateKey(Keys::J));
	rowCal->AddWidget(CreateKey(Keys::K));
	rowCal->AddWidget(CreateKey(Keys::L));
	rowCal->AddWidget(CreateKey(Keys::Semicolon));
	rowCal->AddWidget(CreateKey(Keys::Apostrophe));
	rowCal->AddWidget(CreateKey(Keys::Enter));

	auto rowSzm = secAlpha->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowSzm->AddWidget(CreateKey(Keys::LeftShift));
	rowSzm->AddWidget(CreateKey(Keys::Z));
	rowSzm->AddWidget(CreateKey(Keys::X));
	rowSzm->AddWidget(CreateKey(Keys::C));
	rowSzm->AddWidget(CreateKey(Keys::V));
	rowSzm->AddWidget(CreateKey(Keys::B));
	rowSzm->AddWidget(CreateKey(Keys::N));
	rowSzm->AddWidget(CreateKey(Keys::M));
	rowSzm->AddWidget(CreateKey(Keys::Comma));
	rowSzm->AddWidget(CreateKey(Keys::Period));
	rowSzm->AddWidget(CreateKey(Keys::ForwardSlash));
	rowSzm->AddWidget(CreateKey(Keys::RightShift));

	auto rowCtrl = secAlpha->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowCtrl->AddWidget(CreateKey(Keys::LeftControl));
	rowCtrl->AddWidget(CreateKey(Keys::LeftOs));
	rowCtrl->AddWidget(CreateKey(Keys::LeftAlt));
	rowCtrl->AddWidget(CreateKey(Keys::Space));
	rowCtrl->AddWidget(CreateKey(Keys::RightAlt));
	rowCtrl->AddWidget(yield_shared(new KeyButton("\u2263", "Menu")));
	rowCtrl->AddWidget(CreateKey(Keys::RightControl));

	auto secEdit = mInnerWidget->AddWidget(yield_shared(new LinearPanel(ContentDirection::NextLine)));

	auto rowSys = secEdit->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowSys->AddWidget(CreateKey(Keys::PrintScreen));
	rowSys->AddWidget(yield_shared(new KeyButton("SysRq")));
	rowSys->AddWidget(CreateKey(Keys::ScrollLock));
	rowSys->AddWidget(CreateKey(Keys::PauseBreak));

	auto rowIhpu = secEdit->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowIhpu->AddWidget(CreateKey(Keys::Insert));
	rowIhpu->AddWidget(CreateKey(Keys::Home));
	rowIhpu->AddWidget(CreateKey(Keys::PageUp));

	auto rowDepd = secEdit->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowDepd->AddWidget(CreateKey(Keys::Delete));
	rowDepd->AddWidget(CreateKey(Keys::End));
	rowDepd->AddWidget(CreateKey(Keys::PageDown));

	auto rowArrow0 = secEdit->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowArrow0->AddWidget(yield_shared(new KeyButton(" ")));
	rowArrow0->AddWidget(CreateKey(Keys::ArrowUp));
	rowArrow0->AddWidget(yield_shared(new KeyButton(" ")));

	auto rowArrow1 = secEdit->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowArrow1->AddWidget(CreateKey(Keys::ArrowLeft));
	rowArrow1->AddWidget(CreateKey(Keys::ArrowDown));
	rowArrow1->AddWidget(CreateKey(Keys::ArrowRight));

	auto secNum = mInnerWidget->AddWidget(yield_shared(new LinearPanel(ContentDirection::NextLine)));

	auto rowMedia = secNum->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowMedia->AddWidget(yield_shared(new KeyButton("\U0001F5A9", "Calc")));
	rowMedia->AddWidget(yield_shared(new KeyButton("\u23EE")));
	rowMedia->AddWidget(yield_shared(new KeyButton("\u23EF")));
	rowMedia->AddWidget(yield_shared(new KeyButton("\u23ED")));

	auto rowNumN = secNum->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowNumN->AddWidget(CreateKey(Keys::NumLock));
	rowNumN->AddWidget(CreateKey(Keys::NumForwardSlash));
	rowNumN->AddWidget(CreateKey(Keys::NumAstrisk));
	rowNumN->AddWidget(CreateKey(Keys::NumMinus));

	auto rowNum79 = secNum->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowNum79->AddWidget(CreateKey(Keys::Num7));
	rowNum79->AddWidget(CreateKey(Keys::Num8));
	rowNum79->AddWidget(CreateKey(Keys::Num9));
	rowNum79->AddWidget(CreateKey(Keys::NumPlus));

	auto rowNum46 = secNum->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowNum46->AddWidget(CreateKey(Keys::Num4));
	rowNum46->AddWidget(CreateKey(Keys::Num5));
	rowNum46->AddWidget(CreateKey(Keys::Num6));

	auto rowNum13 = secNum->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowNum13->AddWidget(CreateKey(Keys::Num1));
	rowNum13->AddWidget(CreateKey(Keys::Num2));
	rowNum13->AddWidget(CreateKey(Keys::Num3));
	rowNum13->AddWidget(CreateKey(Keys::NumEnter));

	auto rowNum0 = secNum->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowNum0->AddWidget(CreateKey(Keys::Num0));
	rowNum0->AddWidget(CreateKey(Keys::NumDot));
}

void VirtualKeyboard::CreateKeyLabel
(
	KeySymbol symbol, optional<utf8> l0, optional<utf8> l1, optional<utf8> l2, optional<utf8> l3
)
{
	mKeyLabels.emplace
	(
		symbol,
		array<optional<utf8>, 4> { l0, l1, l2, l3 }
	);
}

shared_ptr<KeyButton> VirtualKeyboard::CreateKey(KeySymbol symbol)
{
	shared_ptr<KeyButton> button;

	if (mKeyLabels.count(symbol))
	{
		const auto &label = mKeyLabels.at(symbol);
		button = yield_shared(new KeyButton(label[0], label[1], label[2], label[3]));
	}
	else
		button = yield_shared(new KeyButton(symbol.GetName(), "?", "?", "?"));

	Key &key = mKeys.emplace_back(button);
	key.mSymbol = symbol;

	button->AddIsPressedChangedHandler
	(
		[this, symbol](auto &&o, auto &&n)
		{
			mKeyIsPressedChanged(symbol, o, n);
		}
	);

	return button;
}

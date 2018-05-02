#include "VirtualKeyboard.hpp"

#include "Unicorn/Xr/Widgets/Containers/GridPanel.hpp"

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
	CreateKeyLabel(Keys::Menu, "\u2263", "Menu");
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
	rowN->AddWidget(CreateKey(Keys::Backspace, 1.5));

	auto rowTqp = secAlpha->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowTqp->AddWidget(CreateKey(Keys::Tab, 1.25));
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
	rowTqp->AddWidget(CreateKey(Keys::Backslash, 1.25));

	auto rowCal = secAlpha->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowCal->AddWidget(CreateKey(Keys::CapsLock, 1.5));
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
	rowCal->AddWidget(CreateKey(Keys::Enter, 2));

	auto rowSzm = secAlpha->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowSzm->AddWidget(CreateKey(Keys::LeftShift, 1.75));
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
	rowSzm->AddWidget(CreateKey(Keys::RightShift, 2.75));

	auto rowCtrl = secAlpha->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	rowCtrl->AddWidget(CreateKey(Keys::LeftControl, 1.25));
	rowCtrl->AddWidget(CreateKey(Keys::LeftOs, 1.25));
	rowCtrl->AddWidget(CreateKey(Keys::LeftAlt, 1.25));
	rowCtrl->AddWidget(CreateKey(Keys::Space, 5.75));
	rowCtrl->AddWidget(CreateKey(Keys::RightAlt, 1.25));
	rowCtrl->AddWidget(CreateKey(Keys::RightOs, 1.25));
	rowCtrl->AddWidget(CreateKey(Keys::Menu, 1.25));
	rowCtrl->AddWidget(CreateKey(Keys::RightControl, 1.25));

	auto secEdit = mInnerWidget->AddWidget(yield_shared(new LinearPanel("Edit Section", ContentDirection::NextLine)));

	auto rowSys = secEdit->AddWidget(yield_shared(new LinearPanel("System Row", ContentDirection::Next)));
	rowSys->AddWidget(CreateKey(Keys::PrintScreen));
	//rowSys->AddWidget(CreateKey(Keys::SystemRequest, "SysRq"));
	rowSys->AddWidget(CreateKey(Keys::ScrollLock));
	rowSys->AddWidget(CreateKey(Keys::PauseBreak));

	auto gridEdit = secEdit->AddWidget(yield_shared(new GridPanel("Edit Grid")));
	gridEdit->GetCells()[0][0] = CreateKey(Keys::Insert);
	gridEdit->GetCells()[1][0] = CreateKey(Keys::Home);
	gridEdit->GetCells()[2][0] = CreateKey(Keys::PageUp);
	gridEdit->GetCells()[0][1] = CreateKey(Keys::Delete);
	gridEdit->GetCells()[1][1] = CreateKey(Keys::End);
	gridEdit->GetCells()[2][1] = CreateKey(Keys::PageDown);
	gridEdit->GetCells()[1][2] = CreateKey(Keys::ArrowUp);
	gridEdit->GetCells()[0][3] = CreateKey(Keys::ArrowLeft);
	gridEdit->GetCells()[1][3] = CreateKey(Keys::ArrowDown);
	gridEdit->GetCells()[2][3] = CreateKey(Keys::ArrowRight);

	auto secNum = mInnerWidget->AddWidget(yield_shared(new LinearPanel("Numpad Section", ContentDirection::NextLine)));

	//auto rowMedia = secNum->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	//rowMedia->AddWidget(CreateKey(Keys::Calculator, "\U0001F5A9", "Calc"));
	//rowMedia->AddWidget(CreateKey(Keys::MediaPrevious, "\u23EE"));
	//rowMedia->AddWidget(CreateKey(Keys::MediaPlayPause, "\u23EF"));
	//rowMedia->AddWidget(CreateKey(Keys::MediaNext, "\u23ED"));

	auto gridNum = secNum->AddWidget(yield_shared(new GridPanel("Numpad Grid")));
	gridNum->GetCells()[0][0] = CreateKey(Keys::NumLock);
	gridNum->GetCells()[1][0] = CreateKey(Keys::NumForwardSlash);
	gridNum->GetCells()[2][0] = CreateKey(Keys::NumAstrisk);
	gridNum->GetCells()[3][0] = CreateKey(Keys::NumMinus);
	gridNum->GetCells()[0][1] = CreateKey(Keys::Num7);
	gridNum->GetCells()[1][1] = CreateKey(Keys::Num8);
	gridNum->GetCells()[2][1] = CreateKey(Keys::Num9);
	gridNum->AddWidget(CreateKey(Keys::NumPlus, 1, 2), GridPanel::Placement({3, 1}, {1, 2}));
	gridNum->GetCells()[0][2] = CreateKey(Keys::Num4);
	gridNum->GetCells()[1][2] = CreateKey(Keys::Num5);
	gridNum->GetCells()[2][2] = CreateKey(Keys::Num6);
	gridNum->GetCells()[0][3] = CreateKey(Keys::Num1);
	gridNum->GetCells()[1][3] = CreateKey(Keys::Num2);
	gridNum->GetCells()[2][3] = CreateKey(Keys::Num3);
	gridNum->AddWidget(CreateKey(Keys::NumEnter, 1, 2), GridPanel::Placement({3, 3}, {1, 2}));
	gridNum->AddWidget(CreateKey(Keys::Num0, 2, 1), GridPanel::Placement({0, 4}, {2, 1}));
	gridNum->GetCells()[2][4] = CreateKey(Keys::NumDot);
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

shared_ptr<KeyButton> VirtualKeyboard::CreateKey(KeySymbol symbol, float widthRatio, float heightRatio)
{
	shared_ptr<KeyButton> button;

	if (mKeyLabels.count(symbol))
	{
		const auto &label = mKeyLabels.at(symbol);
		button = yield_shared(new KeyButton(label[0], label[1], label[2], label[3], widthRatio, heightRatio));
	}
	else
		button = yield_shared(new KeyButton(symbol.GetName(), "?", "?", "?", widthRatio, heightRatio));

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

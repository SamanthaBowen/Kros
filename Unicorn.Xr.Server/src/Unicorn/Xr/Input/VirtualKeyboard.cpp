#include "VirtualKeyboard.hpp"

#include <Unicorn/Aux/Input/Components/Keyboard.hpp>

#include "Unicorn/Xr/Widgets/Containers/GridPanel.hpp"

#include "detail/KeyButton.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Input;
using namespace Unicorn::Aux::Input::Components;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Input::detail;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;

VirtualKeyboard::VirtualKeyboard() :
	WrapperWidget("Unnamed Virtual Keyboard", ContentDirection::Next),
	SimpleKeyboard
	(
		SimpleKeyboard::KeyboardBuilder().AddKeys
		(
			Keyboard::A, Keyboard::B, Keyboard::C, Keyboard::D,
			Keyboard::E, Keyboard::F, Keyboard::G, Keyboard::H,
			Keyboard::I, Keyboard::J, Keyboard::K, Keyboard::L,
			Keyboard::M, Keyboard::N, Keyboard::O, Keyboard::P,
			Keyboard::Q, Keyboard::R, Keyboard::S, Keyboard::T,
			Keyboard::U, Keyboard::V, Keyboard::W, Keyboard::X,
			Keyboard::Y, Keyboard::Z,

			Keyboard::_0, Keyboard::_1, Keyboard::_2, Keyboard::_3,
			Keyboard::_4, Keyboard::_5, Keyboard::_6, Keyboard::_7,
			Keyboard::_8, Keyboard::_9,

			Keyboard::Enter, Keyboard::Escape,
			Keyboard::Backspace, Keyboard::Tab,

			Keyboard::Space, Keyboard::Minus, Keyboard::Equals,
			Keyboard::LeftBracket, Keyboard::RightBracket, Keyboard::Backslash,
			Keyboard::Semicolon, Keyboard::Apostrophe, Keyboard::GraveAccent,
			Keyboard::Comma, Keyboard::Period, Keyboard::ForwardSlash,

			Keyboard::CapsLock,
			Keyboard::F1, Keyboard::F2, Keyboard::F3, Keyboard::F4,
			Keyboard::F5, Keyboard::F6, Keyboard::F7, Keyboard::F8,
			Keyboard::F9, Keyboard::F10, Keyboard::F11, Keyboard::F12,

			Keyboard::PrintScreen, Keyboard::ScrollLock, Keyboard::PauseBreak,

			Keyboard::Insert, Keyboard::Home, Keyboard::PageUp,
			Keyboard::Delete, Keyboard::End, Keyboard::PageDown,

			Keyboard::ArrowRight, Keyboard::ArrowLeft,
			Keyboard::ArrowDown, Keyboard::ArrowUp,

			Keyboard::NumLock, Keyboard::NumForwardSlash,
			Keyboard::NumAstrisk, Keyboard::NumMinus,
			Keyboard::Num7, Keyboard::Num8, Keyboard::Num9,
			Keyboard::Num4, Keyboard::Num5, Keyboard::Num6,
			Keyboard::Num1, Keyboard::Num2, Keyboard::Num3,
			Keyboard::Num0,
			Keyboard::NumPlus, Keyboard::NumEnter, Keyboard::NumDot,

			//CreateKeyLabel(Keyboard::VolumeMute, "\U0001F507", "VM");
			//CreateKeyLabel(Keyboard::VolumeUp, "\U0001F509", "VU");
			//CreateKeyLabel(Keyboard::VolumeDown, "\U0001F50A", "VD");

			Keyboard::LeftControl, Keyboard::LeftShift,
			Keyboard::LeftAlt, Keyboard::LeftOs,
			Keyboard::RightControl, Keyboard::RightShift,
			Keyboard::RightAlt, Keyboard::RightOs,
			Keyboard::Menu
		)
	)
{
	SetupKeyLabels();
	SetupKeys();
}

void VirtualKeyboard::SetupKeyLabels()
{
	CreateKeyLabel(Keyboard::A, "a");
	CreateKeyLabel(Keyboard::B, "b");
	CreateKeyLabel(Keyboard::C, "c");
	CreateKeyLabel(Keyboard::D, "d");
	CreateKeyLabel(Keyboard::E, "e");
	CreateKeyLabel(Keyboard::F, "f");
	CreateKeyLabel(Keyboard::G, "g");
	CreateKeyLabel(Keyboard::H, "h");
	CreateKeyLabel(Keyboard::I, "i");
	CreateKeyLabel(Keyboard::J, "j");
	CreateKeyLabel(Keyboard::K, "k");
	CreateKeyLabel(Keyboard::L, "l");
	CreateKeyLabel(Keyboard::M, "m");
	CreateKeyLabel(Keyboard::N, "n");
	CreateKeyLabel(Keyboard::O, "o");
	CreateKeyLabel(Keyboard::P, "p");
	CreateKeyLabel(Keyboard::Q, "q");
	CreateKeyLabel(Keyboard::R, "r");
	CreateKeyLabel(Keyboard::S, "s");
	CreateKeyLabel(Keyboard::T, "t");
	CreateKeyLabel(Keyboard::U, "u");
	CreateKeyLabel(Keyboard::V, "v");
	CreateKeyLabel(Keyboard::W, "w");
	CreateKeyLabel(Keyboard::X, "x");
	CreateKeyLabel(Keyboard::Y, "y");
	CreateKeyLabel(Keyboard::Z, "z");

	CreateKeyLabel(Keyboard::_0, "0", ")");
	CreateKeyLabel(Keyboard::_1, "1", "!");
	CreateKeyLabel(Keyboard::_2, "2", "@");
	CreateKeyLabel(Keyboard::_3, "3", "#");
	CreateKeyLabel(Keyboard::_4, "4", "$");
	CreateKeyLabel(Keyboard::_5, "5", "%");
	CreateKeyLabel(Keyboard::_6, "6", "^");
	CreateKeyLabel(Keyboard::_7, "7", "&");
	CreateKeyLabel(Keyboard::_8, "8", "*");
	CreateKeyLabel(Keyboard::_9, "9", "(");

	CreateKeyLabel(Keyboard::Enter, "\u21B5", "Enter");
	CreateKeyLabel(Keyboard::Escape, "\u238B", "Esc");
	CreateKeyLabel(Keyboard::Backspace, "\u232B", "Backspace");
	CreateKeyLabel(Keyboard::Tab, "\u21B9", "Tab");

	CreateKeyLabel(Keyboard::Space, " ");
	CreateKeyLabel(Keyboard::Minus, "-", "_");
	CreateKeyLabel(Keyboard::Equals, "=", "+");
	CreateKeyLabel(Keyboard::LeftBracket, "[", "{");
	CreateKeyLabel(Keyboard::RightBracket, "]", "}");
	CreateKeyLabel(Keyboard::Backslash, "\\", "|");
	CreateKeyLabel(Keyboard::Semicolon, ";", ":");
	CreateKeyLabel(Keyboard::Apostrophe, "'", "\"");
	CreateKeyLabel(Keyboard::GraveAccent, "`", "~");
	CreateKeyLabel(Keyboard::Comma, ",", "<");
	CreateKeyLabel(Keyboard::Period, ".", ">");
	CreateKeyLabel(Keyboard::ForwardSlash, "/", "?");

	CreateKeyLabel(Keyboard::CapsLock, "\u21EA", "Caps Lock");
	CreateKeyLabel(Keyboard::F1, "F1");
	CreateKeyLabel(Keyboard::F2, "F2");
	CreateKeyLabel(Keyboard::F3, "F3");
	CreateKeyLabel(Keyboard::F4, "F4");
	CreateKeyLabel(Keyboard::F5, "F5");
	CreateKeyLabel(Keyboard::F6, "F6");
	CreateKeyLabel(Keyboard::F7, "F7");
	CreateKeyLabel(Keyboard::F8, "F8");
	CreateKeyLabel(Keyboard::F9, "F9");
	CreateKeyLabel(Keyboard::F10, "F10");
	CreateKeyLabel(Keyboard::F11, "F11");
	CreateKeyLabel(Keyboard::F12, "F12");

	CreateKeyLabel(Keyboard::PrintScreen, "\u2399", "PrntScrn");
	CreateKeyLabel(Keyboard::ScrollLock, "\u2913", "Scroll Lock");
	CreateKeyLabel(Keyboard::PauseBreak, "Pause/Break");

	CreateKeyLabel(Keyboard::Insert, "Insert");
	CreateKeyLabel(Keyboard::Home, "\u21E4", "Home");
	CreateKeyLabel(Keyboard::PageUp, "\u21F1", "PgUp");
	CreateKeyLabel(Keyboard::Delete, "\u2326", "Delete");
	CreateKeyLabel(Keyboard::End, "\u21E5", "End");
	CreateKeyLabel(Keyboard::PageDown, "\u21F2", "PgDn");

	CreateKeyLabel(Keyboard::ArrowRight, "\u2192");
	CreateKeyLabel(Keyboard::ArrowLeft, "\u2190");
	CreateKeyLabel(Keyboard::ArrowDown, "\u2193");
	CreateKeyLabel(Keyboard::ArrowUp, "\u2191");

	CreateKeyLabel(Keyboard::NumLock, "\u21ED", "Num Lock");
	CreateKeyLabel(Keyboard::NumForwardSlash, "/");
	CreateKeyLabel(Keyboard::NumAstrisk, "*");
	CreateKeyLabel(Keyboard::NumMinus, "-");
	CreateKeyLabel(Keyboard::Num7, "Home", "7");
	CreateKeyLabel(Keyboard::Num8, "\u2191", "8");
	CreateKeyLabel(Keyboard::Num9, "PgUp", "9");
	CreateKeyLabel(Keyboard::Num4, "\u2190", "4");
	CreateKeyLabel(Keyboard::Num5, "", "5");
	CreateKeyLabel(Keyboard::Num6, "\u2192", "6");
	CreateKeyLabel(Keyboard::Num1, "End", "1");
	CreateKeyLabel(Keyboard::Num2, "\u2193", "2");
	CreateKeyLabel(Keyboard::Num3, "PgDn", "3");
	CreateKeyLabel(Keyboard::Num0, "Insert", "0");
	CreateKeyLabel(Keyboard::NumPlus, "+");
	CreateKeyLabel(Keyboard::NumEnter, "Enter");
	CreateKeyLabel(Keyboard::NumDot, "Delete", ".");

	//CreateKeyLabel(Keyboard::VolumeMute, "\U0001F507", "VM");
	//CreateKeyLabel(Keyboard::VolumeUp, "\U0001F509", "VU");
	//CreateKeyLabel(Keyboard::VolumeDown, "\U0001F50A", "VD");

	CreateKeyLabel(Keyboard::LeftControl, "\u2388", "Ctrl");
	CreateKeyLabel(Keyboard::LeftShift, "\u21E7", "Shift");
	CreateKeyLabel(Keyboard::LeftAlt, "\u2387", "Alt");
	CreateKeyLabel(Keyboard::LeftOs, "\u2318", "OS");
	CreateKeyLabel(Keyboard::RightControl, "\u2388", "Ctrl");
	CreateKeyLabel(Keyboard::RightShift, "\u21E7", "Shift");
	CreateKeyLabel(Keyboard::RightAlt, "\u2387\u2325", "AltGr");
	CreateKeyLabel(Keyboard::RightOs, "\u2318", "OS");
	CreateKeyLabel(Keyboard::Menu, "\u2263", "Menu");
}

void VirtualKeyboard::SetupKeys()
{
	// TODO: Use unique_ptr instead.

	auto secAlpha = mInnerWidget->AddWidget(make_shared<LinearPanel>(ContentDirection::NextLine));

	auto rowF = secAlpha->AddWidget(make_shared<LinearPanel>(ContentDirection::Next));
	rowF->AddWidget(CreateKey(Keyboard::Escape));
	rowF->AddWidget(CreateKey(Keyboard::F1));
	rowF->AddWidget(CreateKey(Keyboard::F2));
	rowF->AddWidget(CreateKey(Keyboard::F3));
	rowF->AddWidget(CreateKey(Keyboard::F4));
	rowF->AddWidget(CreateKey(Keyboard::F5));
	rowF->AddWidget(CreateKey(Keyboard::F6));
	rowF->AddWidget(CreateKey(Keyboard::F7));
	rowF->AddWidget(CreateKey(Keyboard::F8));
	rowF->AddWidget(CreateKey(Keyboard::F9));
	rowF->AddWidget(CreateKey(Keyboard::F10));
	rowF->AddWidget(CreateKey(Keyboard::F11));
	rowF->AddWidget(CreateKey(Keyboard::F12));

	auto rowN = secAlpha->AddWidget(make_shared<LinearPanel>(ContentDirection::Next));
	rowN->AddWidget(CreateKey(Keyboard::GraveAccent));
	rowN->AddWidget(CreateKey(Keyboard::_1));
	rowN->AddWidget(CreateKey(Keyboard::_2));
	rowN->AddWidget(CreateKey(Keyboard::_3));
	rowN->AddWidget(CreateKey(Keyboard::_4));
	rowN->AddWidget(CreateKey(Keyboard::_5));
	rowN->AddWidget(CreateKey(Keyboard::_6));
	rowN->AddWidget(CreateKey(Keyboard::_7));
	rowN->AddWidget(CreateKey(Keyboard::_8));
	rowN->AddWidget(CreateKey(Keyboard::_9));
	rowN->AddWidget(CreateKey(Keyboard::_0));
	rowN->AddWidget(CreateKey(Keyboard::Minus));
	rowN->AddWidget(CreateKey(Keyboard::Equals));
	rowN->AddWidget(CreateKey(Keyboard::Backspace, 1.5));

	auto rowTqp = secAlpha->AddWidget(make_shared<LinearPanel>(ContentDirection::Next));
	rowTqp->AddWidget(CreateKey(Keyboard::Tab, 1.25));
	rowTqp->AddWidget(CreateKey(Keyboard::Q));
	rowTqp->AddWidget(CreateKey(Keyboard::W));
	rowTqp->AddWidget(CreateKey(Keyboard::E));
	rowTqp->AddWidget(CreateKey(Keyboard::R));
	rowTqp->AddWidget(CreateKey(Keyboard::T));
	rowTqp->AddWidget(CreateKey(Keyboard::Y));
	rowTqp->AddWidget(CreateKey(Keyboard::U));
	rowTqp->AddWidget(CreateKey(Keyboard::I));
	rowTqp->AddWidget(CreateKey(Keyboard::O));
	rowTqp->AddWidget(CreateKey(Keyboard::P));
	rowTqp->AddWidget(CreateKey(Keyboard::LeftBracket));
	rowTqp->AddWidget(CreateKey(Keyboard::RightBracket));
	rowTqp->AddWidget(CreateKey(Keyboard::Backslash, 1.25));

	auto rowCal = secAlpha->AddWidget(make_shared<LinearPanel>(ContentDirection::Next));
	rowCal->AddWidget(CreateKey(Keyboard::CapsLock, 1.5));
	rowCal->AddWidget(CreateKey(Keyboard::A));
	rowCal->AddWidget(CreateKey(Keyboard::S));
	rowCal->AddWidget(CreateKey(Keyboard::D));
	rowCal->AddWidget(CreateKey(Keyboard::F));
	rowCal->AddWidget(CreateKey(Keyboard::G));
	rowCal->AddWidget(CreateKey(Keyboard::H));
	rowCal->AddWidget(CreateKey(Keyboard::J));
	rowCal->AddWidget(CreateKey(Keyboard::K));
	rowCal->AddWidget(CreateKey(Keyboard::L));
	rowCal->AddWidget(CreateKey(Keyboard::Semicolon));
	rowCal->AddWidget(CreateKey(Keyboard::Apostrophe));
	rowCal->AddWidget(CreateKey(Keyboard::Enter, 2));

	auto rowSzm = secAlpha->AddWidget(make_shared<LinearPanel>(ContentDirection::Next));
	rowSzm->AddWidget(CreateKey(Keyboard::LeftShift, 1.75));
	rowSzm->AddWidget(CreateKey(Keyboard::Z));
	rowSzm->AddWidget(CreateKey(Keyboard::X));
	rowSzm->AddWidget(CreateKey(Keyboard::C));
	rowSzm->AddWidget(CreateKey(Keyboard::V));
	rowSzm->AddWidget(CreateKey(Keyboard::B));
	rowSzm->AddWidget(CreateKey(Keyboard::N));
	rowSzm->AddWidget(CreateKey(Keyboard::M));
	rowSzm->AddWidget(CreateKey(Keyboard::Comma));
	rowSzm->AddWidget(CreateKey(Keyboard::Period));
	rowSzm->AddWidget(CreateKey(Keyboard::ForwardSlash));
	rowSzm->AddWidget(CreateKey(Keyboard::RightShift, 2.75));

	auto rowCtrl = secAlpha->AddWidget(make_shared<LinearPanel>(ContentDirection::Next));
	rowCtrl->AddWidget(CreateKey(Keyboard::LeftControl, 1.25));
	rowCtrl->AddWidget(CreateKey(Keyboard::LeftOs, 1.25));
	rowCtrl->AddWidget(CreateKey(Keyboard::LeftAlt, 1.25));
	rowCtrl->AddWidget(CreateKey(Keyboard::Space, 5.75));
	rowCtrl->AddWidget(CreateKey(Keyboard::RightAlt, 1.25));
	rowCtrl->AddWidget(CreateKey(Keyboard::RightOs, 1.25));
	rowCtrl->AddWidget(CreateKey(Keyboard::Menu, 1.25));
	rowCtrl->AddWidget(CreateKey(Keyboard::RightControl, 1.25));

	auto secEdit = mInnerWidget->AddWidget(make_shared<LinearPanel>("Edit Section", ContentDirection::NextLine));

	auto rowSys = secEdit->AddWidget(make_shared<LinearPanel>("System Row", ContentDirection::Next));
	rowSys->AddWidget(CreateKey(Keyboard::PrintScreen));
	//rowSys->AddWidget(CreateKey(Keyboard::SystemRequest, "SysRq"));
	rowSys->AddWidget(CreateKey(Keyboard::ScrollLock));
	rowSys->AddWidget(CreateKey(Keyboard::PauseBreak));

	auto gridEdit = secEdit->AddWidget(make_shared<GridPanel>("Edit Grid"));
	gridEdit->GetCells()[0][0] = CreateKey(Keyboard::Insert);
	gridEdit->GetCells()[1][0] = CreateKey(Keyboard::Home);
	gridEdit->GetCells()[2][0] = CreateKey(Keyboard::PageUp);
	gridEdit->GetCells()[0][1] = CreateKey(Keyboard::Delete);
	gridEdit->GetCells()[1][1] = CreateKey(Keyboard::End);
	gridEdit->GetCells()[2][1] = CreateKey(Keyboard::PageDown);
	gridEdit->GetCells()[1][2] = CreateKey(Keyboard::ArrowUp);
	gridEdit->GetCells()[0][3] = CreateKey(Keyboard::ArrowLeft);
	gridEdit->GetCells()[1][3] = CreateKey(Keyboard::ArrowDown);
	gridEdit->GetCells()[2][3] = CreateKey(Keyboard::ArrowRight);

	auto secNum = mInnerWidget->AddWidget(make_shared<LinearPanel>("Numpad Section", ContentDirection::NextLine));

	//auto rowMedia = secNum->AddWidget(yield_shared(new LinearPanel(ContentDirection::Next)));
	//rowMedia->AddWidget(CreateKey(Keyboard::Calculator, "\U0001F5A9", "Calc"));
	//rowMedia->AddWidget(CreateKey(Keyboard::MediaPrevious, "\u23EE"));
	//rowMedia->AddWidget(CreateKey(Keyboard::MediaPlayPause, "\u23EF"));
	//rowMedia->AddWidget(CreateKey(Keyboard::MediaNext, "\u23ED"));

	auto gridNum = secNum->AddWidget(make_shared<GridPanel>("Numpad Grid"));
	gridNum->GetCells()[0][0] = CreateKey(Keyboard::NumLock);
	gridNum->GetCells()[1][0] = CreateKey(Keyboard::NumForwardSlash);
	gridNum->GetCells()[2][0] = CreateKey(Keyboard::NumAstrisk);
	gridNum->GetCells()[3][0] = CreateKey(Keyboard::NumMinus);
	gridNum->GetCells()[0][1] = CreateKey(Keyboard::Num7);
	gridNum->GetCells()[1][1] = CreateKey(Keyboard::Num8);
	gridNum->GetCells()[2][1] = CreateKey(Keyboard::Num9);
	gridNum->AddWidget(CreateKey(Keyboard::NumPlus, 1, 2), GridPanel::Placement({3, 1}, {1, 2}));
	gridNum->GetCells()[0][2] = CreateKey(Keyboard::Num4);
	gridNum->GetCells()[1][2] = CreateKey(Keyboard::Num5);
	gridNum->GetCells()[2][2] = CreateKey(Keyboard::Num6);
	gridNum->GetCells()[0][3] = CreateKey(Keyboard::Num1);
	gridNum->GetCells()[1][3] = CreateKey(Keyboard::Num2);
	gridNum->GetCells()[2][3] = CreateKey(Keyboard::Num3);
	gridNum->AddWidget(CreateKey(Keyboard::NumEnter, 1, 2), GridPanel::Placement({3, 3}, {1, 2}));
	gridNum->AddWidget(CreateKey(Keyboard::Num0, 2, 1), GridPanel::Placement({0, 4}, {2, 1}));
	gridNum->GetCells()[2][4] = CreateKey(Keyboard::NumDot);
}

void VirtualKeyboard::CreateKeyLabel
(
	Component<void> component, optional<utf8> l0, optional<utf8> l1, optional<utf8> l2, optional<utf8> l3
)
{
	mKeyLabels.emplace
	(
		component,
		array<optional<utf8>, 4> { l0, l1, l2, l3 }
	);
}

unique_ptr<KeyButton> VirtualKeyboard::CreateKey(Component<void> component, float widthRatio, float heightRatio)
{
	unique_ptr<KeyButton> button;

	if (mKeyLabels.count(component))
	{
		const auto &label = mKeyLabels.at(component);
		button = make_unique<KeyButton>(label[0], label[1], label[2], label[3], widthRatio, heightRatio);
	}
	else
		button = make_unique<KeyButton>(component.GetInfo().Name, "?", "?", "?", widthRatio, heightRatio);

	GetKeySources(component).Click->SetInnerSource(button->GetIsPressedSource());

	return button;
}

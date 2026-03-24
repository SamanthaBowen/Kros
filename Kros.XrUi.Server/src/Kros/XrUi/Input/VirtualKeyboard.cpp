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

#include "VirtualKeyboard.hpp"

#include <Kros/Aux/Input/Components/Keyboard.hpp>

#include "Kros/XrUi/Reference/MeasurementUnits.hpp"
#include "Kros/XrUi/Widgets/Containers/Grid2dContainer.hpp"

#include "SourceVariable.hpp"
#include "detail/KeyButton.hpp"
#include "Components/Virtual.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Input;
using namespace Kros::Aux::Input::Components;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input;
using namespace Kros::XrUi::Input::detail;
using namespace Kros::XrUi::Input::Components;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;

namespace
{
	template <typename T>
	class MultiSourceOutVariable :
		public Variable<T>
	{
		public:
			using typename Variable<T>::ValueChangedHandler;

			MultiSourceOutVariable(const T &initialValue);
			virtual ~MultiSourceOutVariable() = default;

			virtual T GetValue() const override;
			virtual boost::signals2::connection AddValueChangedHandler(ValueChangedHandler &&handler) override;
			virtual void SetValue(const T &value) override;

			void AddOther(std::shared_ptr<Sources::Source<T>> other);
		private:
			T mValue;
			boost::signals2::signal<void (const T &oldValue, const T &newValue)> mValueChanged;
			std::vector<std::shared_ptr<Sources::Source<T>>> mOthers;
	};

	class LevelVariable :
		public Variable<uint8_t>
	{
		private:
			uint8_t mValue;
			boost::signals2::signal<void (const uint8_t &oldValue, const uint8_t &newValue)> mValueChanged;
			std::vector<std::vector<std::shared_ptr<Sources::Source<bool>>>> mOthersByLevelShift;
		public:
			using typename Variable<uint8_t>::ValueChangedHandler;

			LevelVariable(uint8_t initialValue) :
				mValue(initialValue)
			{
			}

			virtual ~LevelVariable() = default;

			virtual uint8_t GetValue() const override
			{
				return mValue;
			}

			virtual boost::signals2::connection AddValueChangedHandler(ValueChangedHandler &&handler) override
			{
				return mValueChanged.connect(std::move(handler));
			}

			virtual void SetValue(const uint8_t &value) override
			{
				mValue = value;

				for (uint8_t levelShift = 0; levelShift < mOthersByLevelShift.size(); ++levelShift)
				{
					const bool hasLevelShift = mValue & (1 << levelShift);

					for (const auto &source : mOthersByLevelShift[levelShift])
						source->SetValue(hasLevelShift);
				}
			}

			void AddOther(uint8_t levelShift, shared_ptr<Sources::Source<bool>> other)
			{
				const auto otherRaw = other.get();

				if (mOthersByLevelShift.size() <= levelShift)
					mOthersByLevelShift.resize(levelShift + 1);

				mOthersByLevelShift[levelShift].push_back(move(other));

				otherRaw->SetValue(mValue & (1 << levelShift));
			}
	};

	template <typename T>
	inline MultiSourceOutVariable<T>::MultiSourceOutVariable(const T &initialValue) :
		mValue(initialValue)
	{
	}

	template <typename T>
	inline T MultiSourceOutVariable<T>::GetValue() const
	{
		return mValue;
	}

	template <typename T>
	inline boost::signals2::connection MultiSourceOutVariable<T>::AddValueChangedHandler(ValueChangedHandler &&handler)
	{
		return mValueChanged.connect(std::move(handler));
	}

	template <typename T>
	inline void MultiSourceOutVariable<T>::SetValue(const T &value)
	{
		const auto oldValue = exchange(mValue, value);

		for (const auto &other : mOthers)
			other->SetValue(mValue);

		mValueChanged(oldValue, mValue);
	}

	template <typename T>
	inline void MultiSourceOutVariable<T>::AddOther(shared_ptr<Sources::Source<T>> other)
	{
		const auto otherRaw = other.get();

		mOthers.push_back(move(other));
		otherRaw->SetValue(mValue);
	}
}

Controller::ControllerBuilder VirtualKeyboard::CreateKeyboardBuilder()
{
	auto keyboardBuilder = Controller::ControllerBuilder();

	for (const auto key : GetDefaultKeys())
	{
		keyboardBuilder.AddField
		(
			key / Generic::Click,
			make_shared<SourceVariable<bool>>
			(
				make_shared<Sources::WrapperSource<bool>>
				(
					make_shared<Sources::StorageSource<bool>>(false)
				)
			)
		);

		keyboardBuilder.AddField
		(
			key / Virtual::Keyboard::Label,
			make_shared<SourceVariable<optional<utf8>>>
			(
				make_shared<Sources::WrapperSource<optional<utf8>>>
				(
					make_shared<Sources::StorageSource<optional<utf8>>>(nullopt)
				)
			)
		);
	}

	keyboardBuilder.AddField
	(
		Virtual::Keyboard::Level,
		make_shared<LevelVariable>(0)
	);

	keyboardBuilder.AddField
	(
		Virtual::Keyboard::NumLocked,
		make_shared<MultiSourceOutVariable<bool>>(false)
	);

	keyboardBuilder.AddField
	(
		Virtual::Keyboard::CapsLocked,
		make_shared<MultiSourceOutVariable<bool>>(false)
	);

	return keyboardBuilder;
}

VirtualKeyboard::VirtualKeyboard() :
	WrapperWidget("Unnamed Virtual Keyboard", DirectionSpec::Next),
	SimpleKeyboard(CreateKeyboardBuilder())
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
	CreateKeyLabel(Keyboard::PageUp, "\u2912", "PgUp");
	CreateKeyLabel(Keyboard::Delete, "\u2326", "Delete");
	CreateKeyLabel(Keyboard::End, "\u21E5", "End");
	CreateKeyLabel(Keyboard::PageDown, "\u2913", "PgDn");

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

namespace
{
	constexpr const auto gap = 0.5*cm;
	constexpr const auto gapHalf = gap/2;
	constexpr const double gapRatio = gap/(2*cm);
}

void VirtualKeyboard::SetupKeys()
{
	// TODO: Use unique_ptr instead.
	// TODO: Remove commented out SetDefaultPadding calls.

	auto secAlpha = mInnerWidget->AddWidget(make_shared<LinearContainer>(DirectionSpec::NextLine));

	// Function Key Row
	/*
	auto rowF = secAlpha->AddWidget(make_shared<LinearContainer>(DirectionSpec::Next));
	rowF->SetDefaultPadding(gapHalf);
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
	*/

	auto rowN = secAlpha->AddWidget(make_shared<LinearContainer>(DirectionSpec::Next));
	//rowN->SetDefaultPadding(gapHalf);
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

	auto rowTqp = secAlpha->AddWidget(make_shared<LinearContainer>(DirectionSpec::Next));
	//rowTqp->SetDefaultPadding(gapHalf);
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

	auto rowCal = secAlpha->AddWidget(make_shared<LinearContainer>(DirectionSpec::Next));
	//rowCal->SetDefaultPadding(gapHalf);
	rowCal->AddWidget(CreateKey(Keyboard::CapsLock, 1.5 + gapRatio/2));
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
	rowCal->AddWidget(CreateKey(Keyboard::Enter, 2 + gapRatio/2));

	auto rowSzm = secAlpha->AddWidget(make_shared<LinearContainer>(DirectionSpec::Next));
	//rowSzm->SetDefaultPadding(gapHalf);
	rowSzm->AddWidget(CreateKey(Keyboard::LeftShift, 1.75 + gapRatio));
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
	rowSzm->AddWidget(CreateKey(Keyboard::RightShift, 2.75 + gapRatio));

	auto rowCtrl = secAlpha->AddWidget(make_shared<LinearContainer>(DirectionSpec::Next));
	//rowCtrl->SetDefaultPadding(gapHalf);
	rowCtrl->AddWidget(CreateKey(Keyboard::LeftControl, 1.25 + 4*gapRatio));
	//rowCtrl->AddWidget(CreateKey(Keyboard::LeftOs, 1.25));
	rowCtrl->AddWidget(CreateKey(Keyboard::LeftAlt, 1.25));
	rowCtrl->AddWidget(CreateKey(Keyboard::Space, 5.75 + 7*gapRatio));
	rowCtrl->AddWidget(CreateKey(Keyboard::RightAlt, 1.25 + 9*gapRatio));
	//rowCtrl->AddWidget(CreateKey(Keyboard::RightOs, 1.25));
	//rowCtrl->AddWidget(CreateKey(Keyboard::Menu, 1.25));
	rowCtrl->AddWidget(CreateKey(Keyboard::RightControl, 1.25 + 4*gapRatio));

	auto secEdit = mInnerWidget->AddWidget(make_shared<LinearContainer>("Edit Section", DirectionSpec::NextLine));

	// System Key Row
	/*
	auto rowSys = secEdit->AddWidget(make_shared<LinearContainer>("System Row", DirectionSpec::Next));
	rowSys->SetDefaultPadding(gapHalf);
	rowSys->AddWidget(CreateKey(Keyboard::PrintScreen));
	//rowSys->AddWidget(CreateKey(Keyboard::SystemRequest, "SysRq"));
	rowSys->AddWidget(CreateKey(Keyboard::ScrollLock));
	rowSys->AddWidget(CreateKey(Keyboard::PauseBreak));
	*/

	auto gridEdit = secEdit->AddWidget(make_shared<Grid2dContainer>("Edit Grid"));
	//gridEdit->SetDefaultPadding(gapHalf);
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

	auto secNum = mInnerWidget->AddWidget(make_shared<LinearContainer>("Numpad Section", DirectionSpec::NextLine));

	//auto rowMedia = secNum->AddWidget(yield_shared(new LinearContainer(DirectionSpec::Next)));
	//rowMedia->AddWidget(CreateKey(Keyboard::Calculator, "\U0001F5A9", "Calc"));
	//rowMedia->AddWidget(CreateKey(Keyboard::MediaPrevious, "\u23EE"));
	//rowMedia->AddWidget(CreateKey(Keyboard::MediaPlayPause, "\u23EF"));
	//rowMedia->AddWidget(CreateKey(Keyboard::MediaNext, "\u23ED"));

	auto gridNum = secNum->AddWidget(make_shared<Grid2dContainer>("Numpad Grid"));
	//gridNum->SetDefaultPadding(gapHalf);
	gridNum->GetCells()[0][0] = CreateKey(Keyboard::NumLock);
	gridNum->GetCells()[1][0] = CreateKey(Keyboard::NumForwardSlash);
	gridNum->GetCells()[2][0] = CreateKey(Keyboard::NumAstrisk);
	gridNum->GetCells()[3][0] = CreateKey(Keyboard::NumMinus);
	gridNum->GetCells()[0][1] = CreateKey(Keyboard::Num7);
	gridNum->GetCells()[1][1] = CreateKey(Keyboard::Num8);
	gridNum->GetCells()[2][1] = CreateKey(Keyboard::Num9);
	gridNum->AddWidget(CreateKey(Keyboard::NumPlus, 1, 2 + gapRatio), Grid2dContainer::Placement({3, 1}, {1, 2}));
	gridNum->GetCells()[0][2] = CreateKey(Keyboard::Num4);
	gridNum->GetCells()[1][2] = CreateKey(Keyboard::Num5);
	gridNum->GetCells()[2][2] = CreateKey(Keyboard::Num6);
	gridNum->GetCells()[0][3] = CreateKey(Keyboard::Num1);
	gridNum->GetCells()[1][3] = CreateKey(Keyboard::Num2);
	gridNum->GetCells()[2][3] = CreateKey(Keyboard::Num3);
	gridNum->AddWidget(CreateKey(Keyboard::NumEnter, 1, 2 + gapRatio), Grid2dContainer::Placement({3, 3}, {1, 2}));
	gridNum->AddWidget(CreateKey(Keyboard::Num0, 2 + gapRatio, 1), Grid2dContainer::Placement({0, 4}, {2, 1}));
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

	const auto clickSource =
		Access<shared_ptr<SourceVariable<bool>>>(component / Generic::Click)->GetInnerSource();
	static_pointer_cast<Sources::WrapperSource<bool>>(clickSource)->SetInnerSource(button->GetIsPressedSource());

	const auto labelSource =
		Access<shared_ptr<SourceVariable<optional<utf8>>>>(component / Virtual::Keyboard::Label)->GetInnerSource();
	static_pointer_cast<Sources::WrapperSource<optional<utf8>>>(labelSource)->SetInnerSource(button->GetOverrideLabelSource());

	if ((component == Keyboard::LeftShift) or (component == Keyboard::RightShift))
		Access<shared_ptr<LevelVariable>>(Virtual::Keyboard::Level)->AddOther(0, button->GetIsToggledSource());
	else if (component == Keyboard::RightAlt)
		Access<shared_ptr<LevelVariable>>(Virtual::Keyboard::Level)->AddOther(1, button->GetIsToggledSource());
	else if (component == Keyboard::NumLock)
		Access<shared_ptr<MultiSourceOutVariable<bool>>>(Virtual::Keyboard::NumLocked)->AddOther(button->GetIsToggledSource());
	else if (component == Keyboard::CapsLock)
		Access<shared_ptr<MultiSourceOutVariable<bool>>>(Virtual::Keyboard::CapsLocked)->AddOther(button->GetIsToggledSource());

	button->SetSpecifiedStyle
	(
		StyleBlock
		{
			LayoutStyleSpec
			{
				PhysicalSizeSpec { widthRatio * 2*cm, heightRatio * 2*cm },									// Size
				BoxThicknessSpec::Unspecified,																// Margin
				LogicalBoxThickness { { gapHalf, gapHalf }, { gapHalf, gapHalf }, { 0.0625*cm, 0*cm } },	// Padding
			}
		}	
	);
	
	return button;
}

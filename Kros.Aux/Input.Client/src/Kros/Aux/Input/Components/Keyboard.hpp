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

#ifndef Kros_Xr_Input_Components_Keyboard_hpp
#define Kros_Xr_Input_Components_Keyboard_hpp

#include "Kros/Aux/Input/Component.hpp"

//! \brief %Keyboard %Components.
namespace Kros::Aux::Input::Components::Keyboard
{
	extern Component<void> A;	//!< Addresses alphabetic key labeled "A".
	extern Component<void> B;	//!< Addresses alphabetic key labeled "B".
	extern Component<void> C;	//!< Addresses alphabetic key labeled "C".
	extern Component<void> D;	//!< Addresses alphabetic key labeled "D".
	extern Component<void> E;	//!< Addresses alphabetic key labeled "E".
	extern Component<void> F;	//!< Addresses alphabetic key labeled "F".
	extern Component<void> G;	//!< Addresses alphabetic key labeled "G".
	extern Component<void> H;	//!< Addresses alphabetic key labeled "H".
	extern Component<void> I;	//!< Addresses alphabetic key labeled "I".
	extern Component<void> J;	//!< Addresses alphabetic key labeled "J".
	extern Component<void> K;	//!< Addresses alphabetic key labeled "K".
	extern Component<void> L;	//!< Addresses alphabetic key labeled "L".
	extern Component<void> M;	//!< Addresses alphabetic key labeled "M".
	extern Component<void> N;	//!< Addresses alphabetic key labeled "N".
	extern Component<void> O;	//!< Addresses alphabetic key labeled "O".
	extern Component<void> P;	//!< Addresses alphabetic key labeled "P".
	extern Component<void> Q;	//!< Addresses alphabetic key labeled "Q".
	extern Component<void> R;	//!< Addresses alphabetic key labeled "R".
	extern Component<void> S;	//!< Addresses alphabetic key labeled "S".
	extern Component<void> T;	//!< Addresses alphabetic key labeled "T".
	extern Component<void> U;	//!< Addresses alphabetic key labeled "U".
	extern Component<void> V;	//!< Addresses alphabetic key labeled "V".
	extern Component<void> W;	//!< Addresses alphabetic key labeled "W".
	extern Component<void> X;	//!< Addresses alphabetic key labeled "X".
	extern Component<void> Y;	//!< Addresses alphabetic key labeled "Y".
	extern Component<void> Z;	//!< Addresses alphabetic key labeled "Z".

	extern Component<void> _0;	//!< Addresses numeric key labeled "0" on the main keyboard.
	extern Component<void> _1;	//!< Addresses numeric key labeled "1" on the main keyboard.
	extern Component<void> _2;	//!< Addresses numeric key labeled "2" on the main keyboard.
	extern Component<void> _3;	//!< Addresses numeric key labeled "3" on the main keyboard.
	extern Component<void> _4;	//!< Addresses numeric key labeled "4" on the main keyboard.
	extern Component<void> _5;	//!< Addresses numeric key labeled "5" on the main keyboard.
	extern Component<void> _6;	//!< Addresses numeric key labeled "6" on the main keyboard.
	extern Component<void> _7;	//!< Addresses numeric key labeled "7" on the main keyboard.
	extern Component<void> _8;	//!< Addresses numeric key labeled "8" on the main keyboard.
	extern Component<void> _9;	//!< Addresses numeric key labeled "9" on the main keyboard.

	extern Component<void> Enter;		//!< Addresses the Enter key on the main keyboard.
	extern Component<void> Escape;		//!< Addresses the Escape/Esc key.
	extern Component<void> Backspace;	//!< Addresses the Backspace key.
	extern Component<void> Tab;			//!< Addresses the Tab key.

	extern Component<void> Space;			//!< Addresses the Space key.
	extern Component<void> Minus;			//!< Addresses the minus ("-") key on the main keyboard.
	extern Component<void> Equals;			//!< Addresses the equals ("=") key.
	extern Component<void> LeftBracket;		//!< Addresses the left square bracket ("[") key.
	extern Component<void> RightBracket;	//!< Addresses the right square bracket ("]") key.
	extern Component<void> Backslash;		//!< Addresses the backslash ("\") key.
	extern Component<void> NumberSign;		//!< Addresses the number sign ("#") key.
	extern Component<void> Semicolon;		//!< Addresses the semicolon (";") key.
	extern Component<void> Apostrophe;		//!< Addresses the apostrophe ("'") key.
	extern Component<void> GraveAccent;		//!< Addresses the grave accent ("`") key.
	extern Component<void> Comma;			//!< Addresses the comma (",") key.
	extern Component<void> Period;			//!< Addresses the period (".") key.
	extern Component<void> ForwardSlash;	//!< Addresses the forward slash ("/") key.

	extern Component<void> CapsLock;		//!< Addresses the Caps Lock key.
	extern Component<void> F1;				//!< Addresses the F1 key.
	extern Component<void> F2;				//!< Addresses the F2 key.
	extern Component<void> F3;				//!< Addresses the F3 key.
	extern Component<void> F4;				//!< Addresses the F4 key.
	extern Component<void> F5;				//!< Addresses the F5 key.
	extern Component<void> F6;				//!< Addresses the F6 key.
	extern Component<void> F7;				//!< Addresses the F7 key.
	extern Component<void> F8;				//!< Addresses the F8 key.
	extern Component<void> F9;				//!< Addresses the F9 key.
	extern Component<void> F10;				//!< Addresses the F10 key.
	extern Component<void> F11;				//!< Addresses the F11 key.
	extern Component<void> F12;				//!< Addresses the F12 key.
	extern Component<void> F13;				//!< Addresses the F13 key.
	extern Component<void> F14;				//!< Addresses the F14 key.
	extern Component<void> F15;				//!< Addresses the F15 key.
	extern Component<void> F16;				//!< Addresses the F16 key.
	extern Component<void> F17;				//!< Addresses the F17 key.
	extern Component<void> F18;				//!< Addresses the F18 key.
	extern Component<void> F19;				//!< Addresses the F19 key.
	extern Component<void> F20;				//!< Addresses the F20 key.
	extern Component<void> F21;				//!< Addresses the F21 key.
	extern Component<void> F22;				//!< Addresses the F22 key.
	extern Component<void> F23;				//!< Addresses the F23 key.
	extern Component<void> F24;				//!< Addresses the F24 key.

	extern Component<void> PrintScreen;		//!< Addresses the Print Screen key.
	extern Component<void> ScrollLock;		//!< Addresses the Scroll Lock key.
	extern Component<void> PauseBreak;		//!< Addresses the Pause/Break key.

	extern Component<void> Insert;		//!< Addresses the Insert key.
	extern Component<void> Home;		//!< Addresses the text navigation Home key.
	extern Component<void> PageUp;		//!< Addresses the text navigation Page Up key.
	extern Component<void> Delete;		//!< Addresses the Delete key.
	extern Component<void> End;			//!< Addresses the text navigation End key.
	extern Component<void> PageDown;	//!< Addresses the text navigation Page Down key.

	extern Component<void> ArrowRight;	//!< Addresses the selection arrow Right key.
	extern Component<void> ArrowLeft;	//!< Addresses the selection arrow Left key.
	extern Component<void> ArrowDown;	//!< Addresses the selection arrow Down key.
	extern Component<void> ArrowUp;		//!< Addresses the selection arrow Up key.

	// TODO: Split off into Numpad namespace?
	extern Component<void> NumLock;				//!< Addresses the Num Lock key on the keypad.
	extern Component<void> NumForwardSlash;		//!< Addresses the forward slash ("/") key on the keypad.
	extern Component<void> NumAstrisk;			//!< Addresses the astrisk ("*") key on the keypad.
	extern Component<void> NumMinus;			//!< Addresses the minus ("-") key on the keypad.
	extern Component<void> NumPlus;				//!< Addresses the plus ("+") key on the keypad.
	extern Component<void> NumEnter;			//!< Addresses the Enter key on the keypad.
	extern Component<void> Num0;				//!< Addresses numeric key labeled "0" on the keypad.
	extern Component<void> Num1;				//!< Addresses numeric key labeled "1" on the keypad.
	extern Component<void> Num2;				//!< Addresses numeric key labeled "2" on the keypad.
	extern Component<void> Num3;				//!< Addresses numeric key labeled "3" on the keypad.
	extern Component<void> Num4;				//!< Addresses numeric key labeled "4" on the keypad.
	extern Component<void> Num5;				//!< Addresses numeric key labeled "5" on the keypad.
	extern Component<void> Num6;				//!< Addresses numeric key labeled "6" on the keypad.
	extern Component<void> Num7;				//!< Addresses numeric key labeled "7" on the keypad.
	extern Component<void> Num8;				//!< Addresses numeric key labeled "8" on the keypad.
	extern Component<void> Num9;				//!< Addresses numeric key labeled "9" on the keypad.
	extern Component<void> NumDot;				//!< Addresses the dot (".") key on the keypad.
	extern Component<void> NumEquals;			//!< Addresses the equals ("=") key on the keypad.
	extern Component<void> NumComma;			//!< Addresses the comma (",") key on the keypad.

	extern Component<void> Hangul;				//!< Addresses the Hangul script selection key.
	extern Component<void> Hanja;				//!< Addresses the Hanja script selection key.
	extern Component<void> Katakana;			//!< Addresses the Katakana script selection key.
	extern Component<void> Hiragana;			//!< Addresses the Hiragana script selection key.
	extern Component<void> ZenkakuHankaku;		//!< Addresses the Zenkaku (fullwidth)/Hankaku (halfwidth) script toggle key.

	extern Component<void> SystemRequest;		//!< Addresses the System Request/Sys Req key.

	extern Component<void> VolumeMute;			//!< Addresses the Mute Volume key.
	extern Component<void> VolumeUp;			//!< Addresses the Increase Volume key.
	extern Component<void> VolumeDown;			//!< Addresses the Decrease Volume key.

	extern Component<void> LeftControl;			//!< Addresses the Control key on the left.
	extern Component<void> LeftShift;			//!< Addresses the Shift key on the left.
	extern Component<void> LeftAlt;				//!< Addresses the Alt key on the left.
	extern Component<void> LeftOs;				//!< Addresses the Operating System or Super key on the left.
	extern Component<void> RightControl;		//!< Addresses the Control key on the right.
	extern Component<void> RightShift;			//!< Addresses the Shift key on the right.
	extern Component<void> RightAlt;			//!< Addresses the Alt key on the right.
	extern Component<void> RightOs;				//!< Addresses the Operating System or Super key on the right.
	extern Component<void> Menu;				//!< Addresses the Menu key.
}

#endif

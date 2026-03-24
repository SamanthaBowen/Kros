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

#ifndef Kros_XrUi_Input_CaretOperation_hpp
#define Kros_XrUi_Input_CaretOperation_hpp

#include "Kros/XrUi/TextCaret.hpp"

namespace Kros::XrUi::Input
{
	/*!
		\brief Holds the data needed to peform a text caret action.

		\tparam T The type of the additional data.
	*/
	template <typename T>
	struct CaretOperation
	{
		std::shared_ptr<const TextCaret> Caret;
		T Value;
	};

	template <>
	struct CaretOperation<void>
	{
		std::shared_ptr<const TextCaret> Caret;
	};
}

#endif

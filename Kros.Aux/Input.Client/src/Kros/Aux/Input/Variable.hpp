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

#ifndef Kros_Aux_Input_Variable_hpp
#define Kros_Aux_Input_Variable_hpp

#include <boost/signals2/signal.hpp>

#include "Source.hpp"

namespace Kros::Aux::Input
{
	/*!
		\brief Represents a input and/or output variable of a Controller or InputMethod.

		\tparam T The variable's value type.
	*/
	template <typename T>
	class Variable;

	template <typename T>
	class Variable<const T> :
		public Source
	{
		public:
			using ValueChangedEvent = typename boost::signals2::signal<void (const T &oldValue, const T &newValue)>;
			using ValueChangedHandler = typename ValueChangedEvent::slot_type;

			virtual ~Variable() = default;

			virtual T GetValue() const = 0;

			//! \param handler A function object with signiture `void (const T& oldValue, const T& newValue)`.
			virtual boost::signals2::connection AddValueChangedHandler(ValueChangedHandler &&handler) = 0;
	};

	template <typename T>
	class Variable :
		public Variable<const T>
	{
		public:
			virtual ~Variable() = default;

			virtual void SetValue(const T &value) = 0;
	};
}

#endif

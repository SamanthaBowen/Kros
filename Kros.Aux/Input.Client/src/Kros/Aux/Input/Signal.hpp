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

#ifndef Kros_Aux_Input_Signal_hpp
#define Kros_Aux_Input_Signal_hpp

#include <functional>
#include <boost/signals2/connection.hpp>

#include "Source.hpp"

namespace Kros::Aux::Input
{
	/*!
		\brief Represents a input event sent from the Controller or InputMethod.

		\tparam T The type of data sent with each event occurence.
	*/
	template <typename T>
	class InSignal :
		public virtual Source
	{
		public:
			virtual ~InSignal() = default;

			virtual boost::signals2::connection AddSignaledHandler(std::function<void (const T &value)> handler) = 0;
	};

	template <>
	class InSignal<void> :
		public virtual Source
	{
		public:
			virtual ~InSignal() = default;

			virtual boost::signals2::connection AddSignaledHandler(std::function<void ()> handler) = 0;
	};

	/*!
		\brief Represents a output event provider that sends to the Controller or InputMethod.

		\tparam T The type of data sent with each event occurence.
	*/
	template <typename T>
	class OutSignal :
		public virtual Source
	{
		public:
			virtual ~OutSignal() = default;

			virtual void Signal(const T &value) = 0;
	};

	template <>
	class OutSignal<void> :
		public virtual Source
	{
		public:
			virtual ~OutSignal() = default;

			virtual void Signal() = 0;
	};
}

#endif

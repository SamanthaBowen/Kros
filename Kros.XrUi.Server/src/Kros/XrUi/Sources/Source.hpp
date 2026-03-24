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

#ifndef Kros_XrUi_Sources_Source_hpp
#define Kros_XrUi_Sources_Source_hpp

#include <optional>
#include <boost/signals2/signal.hpp>

namespace Kros::XrUi::Sources
{
	/*!
		\brief Represents an variable value to read or write.

		\tparam T The value type.
	*/
	template <typename T>
	class Source
	{
		public:
			using ValueType = T;

			using ValueChangedEvent = typename boost::signals2::signal<void (const std::optional<T> &oldValue, const std::optional<T> &newValue)>;
			using ValueChangedHandler = typename ValueChangedEvent::slot_type;

			virtual ~Source() = default;

			virtual bool CanGetValue() const = 0;	//!< Get whether this Source can be read from.
			virtual const T GetValue() const = 0;	//!< Get the current value.

			/*!
				\brief Try to get the current value.

				\return If able to read, the current value. Otherwise, an empty optional.
			*/
			virtual const std::optional<T> TryGetValue() const = 0;

			virtual bool CanSetValue() const = 0;		//!< Get whether this Source can be written to.
			virtual void SetValue(const T &value) = 0;	//!< Set the current value.

			/*!
				\brief Try to set the current value.

				\return Whether this Source was able to write the new value.
			*/
			virtual bool TrySetValue(const T &value) = 0;

			/*!
				\brief Add handler for the value changed event.

				\param handler A function object with the signiture `void (const std::optional<T>& oldValue, const std::optional<T>& newValue)`.
			*/
			virtual boost::signals2::connection AddValueChangedHandler(const ValueChangedHandler &handler) = 0;
	};
}

#endif

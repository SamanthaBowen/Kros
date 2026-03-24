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

#ifndef Kros_Utils_runtime_enum_hpp
#define Kros_Utils_runtime_enum_hpp

#include <initializer_list>
#include <map>
#include <string>
#include <string_view>
#include <type_traits>

#include "Kros/Utils/Typetraits/fast_value.hpp"

namespace Kros::Utils
{
	template <typename T>
	class runtime_enum_value;

	/*!
		\brief Represents an enum type created at runtime.

		Allows enum types to be created at runtime.

		\tparam T The underlying value type (similar to how a real enum has an underlying value type).
	*/
	template <typename T>
	class runtime_enum
	{
		friend Utils::runtime_enum_value<T>;

		public:
			using underlying_type = T;
			using value_type = runtime_enum_value<T>;

			runtime_enum(const runtime_enum &other) = delete;
			runtime_enum(runtime_enum &&other) = delete;

			/*!
				\brief Construct a runtype enum with the named values in values.
			*/
			explicit runtime_enum(std::initializer_list<std::pair<std::string_view, T>> values);

			/*!
				\brief Construct a runtype enum with the named values in values.
			*/
			explicit runtime_enum(const std::vector<std::pair<std::string, T>> &values);

			/*!
				\brief Get the enum value based on the value name.

				\returns A runtime_enum_value with the name name.
			*/
			value_type operator[](std::string_view name) const;

			/*!
				\brief Cast value to the enum value of this enum.

				\returns A runtime_enum_value with the underlying value value.
			*/
			value_type operator()(underlying_type value) const;
		private:
			struct value_impl;

			std::map<std::string, value_impl> mValuesByName;
			std::map<underlying_type, const value_impl*> mValuesByValue;
	};

	/*!
		\brief Represents a value of a runtime_enum.

		\tparam T The underlying value type (similar to how a real enum has an underlying value type).
	*/
	template <typename T>
	class runtime_enum_value
	{
		friend Utils::runtime_enum<T>;

		public:
			using underlying_type = T;
			using enum_type = runtime_enum<T>;

			/*!
				\brief Compare for equality.

				\returns Whether this and rhs are of the same runtime_enum and the same underlying value.
			*/
			bool operator ==(const runtime_enum_value<T> &rhs) const;

			/*!
				\brief Compare for inequality.

				\returns Whether this and rhs are of different runtime_enum or different underlying value.
			*/
			bool operator !=(const runtime_enum_value<T> &rhs) const;

			/*!
				\brief Cast to the underlying type.

				Same as get_value.
			*/
			explicit operator underlying_type() const;

			/*!
				\brief Gets the runtime_enum this belongs to.
			*/
			const enum_type &get_enum() const;

			/*!
				\brief Gets the name of this named value within the enum.
			*/
			const std::string &get_name() const;

			/*!
				\brief Gets the underlying value of this named value within the enum.
			*/
			underlying_type get_value() const;
		private:
			const typename enum_type::value_impl *mImpl;

			constexpr explicit runtime_enum_value(const typename enum_type::value_impl *impl);
	};

	template <typename T>
	struct runtime_enum<T>::value_impl
	{
		runtime_enum *Enum;
		std::string Name;
		underlying_type Value;

		inline value_impl(runtime_enum *enum_, std::string_view name, underlying_type value) :
			Enum(enum_), Name(name), Value(value)
		{
		}
	};

	template <typename T>
	runtime_enum<T>::runtime_enum(std::initializer_list<std::pair<std::string_view, underlying_type>> values)
	{
		for (const auto &value : values)
		{
			mValuesByName.emplace
			(
				std::piecewise_construct,
				std::make_tuple(value.first),
				std::make_tuple(this, value.first, value.second)
			);
		}

		for (const auto &nameValuePair : mValuesByName)
			mValuesByValue.emplace(nameValuePair.second.Value, &nameValuePair.second);
	}

	template <typename T>
	runtime_enum<T>::runtime_enum(const std::vector<std::pair<std::string, underlying_type>> &values)
	{
		for (const auto &value : values)
		{
			mValuesByName.emplace
			(
				std::piecewise_construct,
				std::make_tuple(value.first),
				std::make_tuple(this, value.first, value.second)
			);
		}

		for (const auto &nameValuePair : mValuesByName)
			mValuesByValue.emplace(nameValuePair.second.Value, &nameValuePair.second);
	}

	template <typename T>
	inline runtime_enum_value<T> runtime_enum<T>::operator[](std::string_view name) const
	{
		return value_type(&(mValuesByName.at(name)));
	}

	template <typename T>
	inline runtime_enum_value<T> runtime_enum<T>::operator()(underlying_type value) const
	{
		return value_type(mValuesByValue.at(value));
	}

	template <typename T>
	inline constexpr runtime_enum_value<T>::runtime_enum_value(const typename enum_type::value_impl *impl) :
		mImpl(impl)
	{
	}

	template <typename T>
	inline bool runtime_enum_value<T>::operator ==(const runtime_enum_value<T> &rhs) const
	{
		return mImpl == rhs.mImpl;
	}

	template <typename T>
	inline bool runtime_enum_value<T>::operator !=(const runtime_enum_value<T> &rhs) const
	{
		return mImpl != rhs.mImpl;
	}

	template <typename T>
	inline runtime_enum_value<T>::operator T() const
	{
		return get_value();
	}

	template <typename T>
	inline const runtime_enum<T> &runtime_enum_value<T>::get_enum() const
	{
		return *(mImpl->Enum);
	}

	template <typename T>
	inline const std::string &runtime_enum_value<T>::get_name() const
	{
		return mImpl->Name;
	}

	template <typename T>
	inline T runtime_enum_value<T>::get_value() const
	{
		return mImpl->Value;
	}
}

#endif

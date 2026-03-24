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

#ifndef Kros_Utils_error_or_hpp
#define Kros_Utils_error_or_hpp

#include <system_error>
#include <variant>

namespace Kros::Utils
{
	template <typename T>
	class error_or
	{
		public:
			error_or(const T& value);
			error_or(T&& value);
			error_or(std::error_code error);
			
			explicit operator std::error_code() const;
			operator bool() const;
			
			bool success() const;
			const T& value() const&;
			T& value() &;
			T&& value() &&;
			std::error_code error() const;
		private:
			std::variant<std::error_code, T> mValue;
	};
	
	template <>
	class error_or<void>
	{
		public:
			error_or() = default;
			error_or(std::error_code error);
			
			operator std::error_code() const;
			operator bool() const;
			
			bool success() const;
			void value() const;
			std::error_code error() const;
		private:
			std::error_code mError;
	};
	
	template <typename T>
	inline error_or<T>::error_or(const T& value) :
		mValue(std::in_place_type<T>, value)
	{
	}
	
	template <typename T>
	inline error_or<T>::error_or(T&& value) :
		mValue(std::in_place_type<T>, std::move(value))
	{
	}
	
	template <typename T>
	inline error_or<T>::error_or(std::error_code error) :
		mValue(std::in_place_type<std::error_code>, std::move(error))
	{
	}
	
	inline error_or<void>::error_or(std::error_code error) :
		mError(std::move(error))
	{
	}
	
	template <typename T>
	inline error_or<T>::operator std::error_code() const
	{
		return error();
	}
	
	inline error_or<void>::operator std::error_code() const
	{
		return error();
	}
	
	template <typename T>
	inline error_or<T>::operator bool() const
	{
		return success();
	}
	
	inline error_or<void>::operator bool() const
	{
		return success();
	}
	
	template <typename T>
	inline bool error_or<T>::success() const
	{
		return std::get_if<T>(&mValue);
	}
	
	inline bool error_or<void>::success() const
	{
		return !bool(mError);
	}
	
	template <typename T>
	inline const T& error_or<T>::value() const&
	{
		if (const auto value = std::get_if<T>(&mValue))
			return *value;
		else
			throw std::system_error(error());
	}
	
	template <typename T>
	inline T& error_or<T>::value() &
	{
		if (const auto value = std::get_if<T>(&mValue))
			return *value;
		else
			throw std::system_error(error());
	}
	
	template <typename T>
	inline T&& error_or<T>::value() &&
	{
		if (const auto value = std::get_if<T>(&mValue))
			return std::move(*value);
		else
			throw std::system_error(error());
	}
	
	inline void error_or<void>::value() const
	{
		if (!success())
			throw std::system_error(error());
	}
	
	template <typename T>
	inline std::error_code error_or<T>::error() const
	{
		if (success())
			return std::error_code();
		else
			return std::get<std::error_code>(mValue);
	}
	
	inline std::error_code error_or<void>::error() const
	{
		return mError;
	}
}

#endif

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

#ifndef Kros_Utils_Posix_PosixError_hpp
#define Kros_Utils_Posix_PosixError_hpp

#include <memory>
#include <stdexcept>
#include <system_error>

namespace Kros::Utils::Posix
{
	namespace detail
	{
		std::errc GetCurrentErrorValue();
	}

	/*!
		\brief Throw an exception if the given POSIX function result is not successful.

		\param result The result of a POSIX function call.
		\returns result, unless an exception is thrown.
	*/
	template <typename T>
	inline T check(T result)
	{
		if (result == -1)
			throw std::system_error(std::make_error_code(detail::GetCurrentErrorValue()));

		return result;
	}

	// TODO: Change int &errorNumber to std::errc &errorValue.
	/*!
		\brief Write an error number to errorNumber based on POSIX function result.

		\param result The result of a POSIX function call.
		\param errorNumber Output reference to error number.
		\returns result
	*/
	template <typename T>
	inline T check(T result, int &errorNumber)
	{
		if (result == -1)
			errorNumber = int(detail::GetCurrentErrorValue());
		else
			errorNumber = 0;

		return result;
	}
}

#endif

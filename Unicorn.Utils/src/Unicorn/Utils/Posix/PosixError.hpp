#ifndef Unicorn_Utils_Posix_PosixError_hpp
#define Unicorn_Utils_Posix_PosixError_hpp

#include <memory>
#include <stdexcept>
#include <system_error>

namespace Unicorn::Utils::Posix
{
	namespace detail
	{
		std::errc GetCurrentErrorValue();
	}

	template <typename T>
	inline T check(T result)
	{
		if (result == -1)
			throw std::system_error(std::make_error_code(detail::GetCurrentErrorValue()));

		return result;
	}

	// TODO: Change int &errorNumber to std::errc &errorValue.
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

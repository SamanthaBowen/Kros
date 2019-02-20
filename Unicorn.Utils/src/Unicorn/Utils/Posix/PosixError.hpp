#ifndef Unicorn_Utils_Posix_PosixError_hpp
#define Unicorn_Utils_Posix_PosixError_hpp

#include <memory>
#include <stdexcept>
#include <system_error>

namespace Unicorn::Utils::Posix
{
	// TODO: `std::system_error` makes `PosixError` obsolete. We only need to keep the `check` functions.
	class PosixError :
		public std::exception
	{
		public:
			static int GetCurrentErrorNumber();
			static PosixError GetCurrent();

			inline PosixError(int errorNumber);

			inline PosixError(std::errc errorNumber) :
				PosixError(int(errorNumber))
			{
			}

			virtual const char *what() const noexcept override;
		private:
			static std::unique_ptr<char[]> MakeErrorString(int errorCode) noexcept;

			int mErrorCode;
			std::unique_ptr<char[]> mErrorString;
	};

	inline PosixError::PosixError(int errorNumber) :
		mErrorCode(errorNumber),
		mErrorString(MakeErrorString(errorNumber))
	{
	}

	template <typename T>
	inline T check(T result)
	{
		if (result == -1)
			throw PosixError::GetCurrent();

		return result;
	}

	template <typename T>
	inline T check(T result, int &errorNumber)
	{
		if (result == -1)
			errorNumber = PosixError::GetCurrentErrorNumber();
		else
			errorNumber = 0;

		return result;
	}
}

#endif

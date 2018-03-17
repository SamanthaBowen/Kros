#ifndef Unicorn_Utils_Posix_PosixError_hpp
#define Unicorn_Utils_Posix_PosixError_hpp

#include <stdexcept>

namespace Unicorn
{
namespace Utils
{
namespace Posix
{
	class PosixError :
		std::exception
	{
		public:
			static int GetCurrentErrorNumber();
			static PosixError GetCurrent();

			inline PosixError(int errorNumber) :
				mErrorCode(errorNumber)
			{
			}

			virtual const char *what() const noexcept override;
		private:
			int mErrorCode;
	};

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
}
}

#endif

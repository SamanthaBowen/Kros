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
			static PosixError GetCurrent();

			inline PosixError(int errorNumber) :
				mErrorCode(errorNumber)
			{
			}

			virtual const char *what() const noexcept override;
		private:
			int mErrorCode;
	};

	inline int check(int result)
	{
		if (result == -1)
			throw PosixError::GetCurrent();

		return result;
	}
}
}
}

#endif

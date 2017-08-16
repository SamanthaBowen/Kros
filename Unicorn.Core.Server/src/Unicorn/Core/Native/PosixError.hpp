#ifndef Unicorn_Core_Native_PosixError_hpp
#define Unicorn_Core_Native_PosixError_hpp

#include <stdexcept>

namespace Unicorn
{
namespace Core
{
namespace Native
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

	// TODO: Move to Unicorn.Utils.Posix?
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

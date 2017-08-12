#include "PosixError.hpp"

#include <cstring>
#include <cerrno>

using namespace std;
using namespace Unicorn::Core::Native;

PosixError PosixError::GetCurrent()
{
	return PosixError(errno);
}

const char *PosixError::what() const noexcept
{
	try
	{
		return strerror(mErrorCode);
	}
	catch (...)
	{
		return "Unknown Error";
	}
}

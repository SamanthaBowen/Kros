#include "PosixError.hpp"

#include <cstring>
#include <cerrno>

using namespace std;
using namespace Unicorn::Utils::Posix;

int PosixError::GetCurrentErrorNumber()
{
	return errno;
}

PosixError PosixError::GetCurrent()
{
	return PosixError(errc(GetCurrentErrorNumber()));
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

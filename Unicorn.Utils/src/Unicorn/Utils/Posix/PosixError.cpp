#include "PosixError.hpp"

#include <cstring>
#include <cerrno>

using namespace std;
using namespace Unicorn::Utils::Posix;

unique_ptr<char[]> PosixError::MakeErrorString(int errorCode) noexcept
{
	const char *cstr = strerror(errorCode);
	const auto length = strlen(cstr);

	auto str = unique_ptr<char[]>(new(nothrow) char[length + 1]);

	if (str)
		memcpy(str.get(), cstr, length + 1);

	return str;
}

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
		if (mErrorString)
			return mErrorString.get();
		else
			return strerror(mErrorCode);
	}
	catch (...)
	{
		return "Unknown Error";
	}
}

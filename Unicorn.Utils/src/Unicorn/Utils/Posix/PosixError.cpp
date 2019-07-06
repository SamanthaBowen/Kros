#include "PosixError.hpp"

#include <cstring>
#include <cerrno>

using namespace std;
using namespace Unicorn::Utils::Posix;

errc detail::GetCurrentErrorValue()
{
	return errc(errno);
}

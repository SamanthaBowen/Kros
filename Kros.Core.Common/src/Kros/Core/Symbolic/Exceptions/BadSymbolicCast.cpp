#include "BadSymbolicCast.hpp"

using namespace std;
using namespace Kros::Core::Symbolic;

BadSymbolicCast::BadSymbolicCast(const string &message) :
	mMessage(message)
{
}

const char *BadSymbolicCast::what() const noexcept
{
	return mMessage.c_str();
}

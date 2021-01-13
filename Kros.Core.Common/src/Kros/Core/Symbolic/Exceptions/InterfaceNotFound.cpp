#include "InterfaceNotFound.hpp"

using namespace std;
using namespace Unicorn::Core::Symbolic;

InterfaceNotFound::InterfaceNotFound(const string &message) :
	mMessage(message)
{
}

const char *InterfaceNotFound::what() const noexcept
{
	return mMessage.c_str();
}

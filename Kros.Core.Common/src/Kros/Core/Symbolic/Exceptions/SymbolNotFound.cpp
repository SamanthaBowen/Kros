#include "SymbolNotFound.hpp"

using namespace std;
using namespace Unicorn::Core::Symbolic;

SymbolNotFound::SymbolNotFound(const string &message) :
	mMessage(message)
{
}

const char *SymbolNotFound::what() const noexcept
{
	return mMessage.c_str();
}

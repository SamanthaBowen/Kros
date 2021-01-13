#include "BadEvaluation.hpp"

using namespace std;
using namespace Kros::Core::Symbolic;

BadEvaluation::BadEvaluation(const string &message) :
	mMessage(message)
{
}

const char *BadEvaluation::what() const noexcept
{
	return mMessage.c_str();
}

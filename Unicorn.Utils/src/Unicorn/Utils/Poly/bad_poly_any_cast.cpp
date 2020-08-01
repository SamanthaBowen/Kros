#include "bad_poly_any_cast.hpp"

using namespace std;
using namespace Unicorn::Utils;

bad_poly_any_cast::bad_poly_any_cast() :
	bad_poly_any_cast("Bad poly_any cast")
{
}

bad_poly_any_cast::bad_poly_any_cast(const string &message) :
	mMessage(make_shared<string>(message))
{
}

bad_poly_any_cast::bad_poly_any_cast(const char *message) :
	mMessage(make_shared<string>(message))
{
}

const char *bad_poly_any_cast::what() const noexcept
{
	return mMessage->c_str();
}

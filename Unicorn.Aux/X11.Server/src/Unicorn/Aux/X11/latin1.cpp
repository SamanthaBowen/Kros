#include "latin1.hpp"

#include <boost/locale/encoding.hpp>

using namespace std;
using namespace boost::locale::conv;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::X11;

latin1::latin1(const utf8 &u8) :
	mData(from_utf(static_cast<const string &>(u8), "Latin1", stop))
{
}

latin1::latin1(const string &data) :
	mData(data)
{
}

latin1::latin1(string &&data) :
	mData(move(data))
{
}

latin1::operator utf8() const
{
	return to_utf<char>(mData, "Latin1");
}

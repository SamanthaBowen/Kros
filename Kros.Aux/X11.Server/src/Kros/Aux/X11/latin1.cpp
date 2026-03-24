/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "latin1.hpp"

#include <boost/locale/encoding.hpp>

using namespace std;
using namespace boost::locale::conv;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::X11;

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

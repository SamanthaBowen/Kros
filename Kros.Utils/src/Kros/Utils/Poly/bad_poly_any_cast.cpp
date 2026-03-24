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

#include "bad_poly_any_cast.hpp"

using namespace std;
using namespace Kros::Utils;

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

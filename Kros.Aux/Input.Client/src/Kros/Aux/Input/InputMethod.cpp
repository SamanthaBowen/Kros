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

#include "InputMethod.hpp"

using namespace std;
using namespace boost::adaptors;
using namespace Kros::Aux::Input;

InputMethod::InputMethod(InputMethodBuilder &&builder) :
	mFields(move(builder.mFields))
{
}

optional<reference_wrapper<const any>> InputMethod::TryAccess(Action<void> action) const
{
	if (mFields.count(action))
		return mFields.at(action);
	else
		return nullopt;
}

const any &InputMethod::Access(Action<void> action) const
{
	if (const auto result = TryAccess(action))
		return *result;
	else
		throw out_of_range("Input Method does not have a field for action \"" + to_string(action) + "\".");
}

InputMethod::FieldKeys InputMethod::GetActions() const
{
	return mFields | map_keys;
}

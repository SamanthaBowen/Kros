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

#include "Controller.hpp"

using namespace std;
using namespace Kros::Aux::Input;

Controller::Controller(ControllerBuilder &&builder) :
	mFields(move(builder.mFields))
{
}

const std::any *Controller::TryAccess(const Path<void> &path) const
{
	for (Path<void> p = path; !p.empty(); p = p.parent_path())
	{
		if (mFields.count(p))
		{
			const auto pLength = p.length();

			if (pLength == path.length())
				return &(mFields.at(p).Access());
			else
				return mFields.at(p).TryAccess(Path<void>(path.begin() + pLength, path.end()));
		}
	}

	return nullptr;
}

const any &Controller::Access(const Path<void> &path) const
{
	if (const auto result = TryAccess(path))
		return *result;
	else
		throw out_of_range("Controller does not have a field at path \"" + to_string(path) + "\".");
}

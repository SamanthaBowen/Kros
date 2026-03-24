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

#include "ControllerProvider.hpp"

using namespace std;
using namespace Kros::Aux::Input;

vector<shared_ptr<Controller>> ControllerProvider::GetControllers() const
{
	return vector<shared_ptr<Controller>>(mControllers.begin(), mControllers.end());
}

void ControllerProvider::AddController(shared_ptr<Controller> controller)
{
	if (!mControllers.contains(controller))
	{
		mControllers.insert(controller);
		mControllerAdded(controller);
	}
}

void ControllerProvider::RemoveController(const shared_ptr<Controller>& controller)
{
	if (mControllers.erase(controller))
		mControllerRemoved(controller);
}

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

#include "ProcedureMap.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail;

ProcedureMap::ProcedureMap()
{
}

ProcedureMap &ProcedureMap::GetInstance()
{
	static ProcedureMap gInstance;

	return gInstance;
}

void *ProcedureMap::Get(const string &name) const
{
	if (mMap.count(name) > 0)
		return mMap.at(name);
	else
		return nullptr;
}

void ProcedureMap::Add(string &&name, void *value)
{
	mMap.emplace(move(name), value);
}

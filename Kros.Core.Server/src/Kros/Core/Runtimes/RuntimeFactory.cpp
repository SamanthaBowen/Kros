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

#include "RuntimeFactory.hpp"

#include <Kros/Core/detail/symbols.hpp>
#include <Kros/Core/Contexts/Context.hpp>

using namespace std;
using namespace Kros::Core;

// TODO:
/*
Symbol RuntimeFactory::symbol()
{
	return detail::symbols::RuntimeFactory::symbol();
}

OpaqueClass RuntimeFactory::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<RuntimeFactory>();

	return gSymbolicType;
}
*/

RuntimeFactory::RuntimeFactory(RuntimeFactoryInputType setupType) :
	mSetupType(move(setupType))
{
}

shared_ptr<Runtime> RuntimeFactory::CreateRuntime(const RuntimeSetup& obj)
{
	if (mSetupType.Contains(obj))
		return CreateRuntimeImpl(obj);
	else
		throw invalid_argument("Wrong runtime type.");
}

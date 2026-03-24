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

#include "Application.hpp"

#include <Kros/Core/detail/symbols.hpp>

#include "Kros/Core/Domain.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;

Symbol Application::symbol()
{
	return detail::symbols::Application::symbol();
}

OpaqueClass Application::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<Application>();

	return gSymbolicType;
}

Application::Application(poly_any<RuntimeSetup> initialRuntimeSetup) :
	Application({}, move(initialRuntimeSetup))
{
}

Application::Application
(
	unordered_set<Symbol> instanceNamedOpaqueProcFuncSymbols,
	poly_any<RuntimeSetup> initialRuntimeSetup
) :
	Application({}, move(instanceNamedOpaqueProcFuncSymbols), move(initialRuntimeSetup))
{
}

Application::Application
(
	unordered_set<TaskClass> taskClasses,
	unordered_set<Symbol> instanceNamedOpaqueProcFuncSymbols,
	poly_any<RuntimeSetup> initialRuntimeSetup
) :
	Opaque(symbolic_type()),
	mTaskClasses(move(taskClasses)),
	mInstanceNamedOpaqueProcFuncSymbols(move(instanceNamedOpaqueProcFuncSymbols)),
	mInitialRuntimeSetup(move(initialRuntimeSetup))
{
}

shared_ptr<AppInstance> Application::CreateAppInstance()
{
	return Domain::GetCurrent()->CreateAppInstance(static_pointer_cast<Application>(shared_from_this()));
}

future<OpaqueProcFunc> Application::GetInstanceNamedOpaqueProcFunc(Symbol symbol)
{
	return CreateAppInstance()->GetNamedOpaqueProcFunc(symbol);
}

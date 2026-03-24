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

#include "Task.hpp"

#include "Kros/Core/Domain.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

Symbol Task::symbol()
{
	return symbols::Task::symbol();
}

OpaqueClass Task::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<Task>();

	return gSymbolicType;
}

Intent Task::GetIntent() const
{
	return GetIntentImpl();
}

shared_ptr<Runtime> Task::GetRuntime()
{
	return GetParent()->GetRuntime();
}

shared_ptr<AppInstance> Task::GetAppInstance()
{
	return GetParent()->GetAppInstance();
}

shared_ptr<Domain> Task::GetDomain()
{
	if (const auto domain = dynamic_pointer_cast<Domain>(shared_from_this()))
		return domain;
	else
		return GetParent()->GetDomain();
}

shared_ptr<Task> Task::GetTask()
{
	return dynamic_pointer_cast<Task>(shared_from_this());
}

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

#include "EntryContext.hpp"

#include "Kros/Core/Domain.hpp"

using namespace std;
using namespace Kros::Core;

EntryContext::EntryContext(shared_ptr<Runtime> runtime) :
	// TODO: symbolic_type
	Opaque(Context::symbolic_type()),
	mRuntime(move(runtime))
{
}

shared_ptr<Runtime> EntryContext::GetRuntime()
{
	return mRuntime;
}

shared_ptr<AppInstance> EntryContext::GetAppInstance()
{
	return GetRuntime()->GetAppInstance();
}

shared_ptr<Domain> EntryContext::GetDomain()
{
	return GetAppInstance()->GetDomain();
}

shared_ptr<Task> EntryContext::GetTask()
{
	return GetDomain()->GetSystem();
}

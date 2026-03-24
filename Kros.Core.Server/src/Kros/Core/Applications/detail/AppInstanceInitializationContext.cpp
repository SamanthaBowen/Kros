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

#include "AppInstanceInitializationContext.hpp"

#include "Kros/Core/Domain.hpp"
#include "Kros/Core/Applications/AppInstance.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

AppInstanceInitializationContext::AppInstanceInitializationContext(shared_ptr<AppInstance> appInstance) :
	// TODO: symbolic_type
	Opaque(Context::symbolic_type()),
	mAppInstance(move(appInstance))
{
}

shared_ptr<Runtime> AppInstanceInitializationContext::GetRuntime()
{
	return nullptr;
}

shared_ptr<AppInstance> AppInstanceInitializationContext::GetAppInstance()
{
	return mAppInstance;
}

shared_ptr<Domain> AppInstanceInitializationContext::GetDomain()
{
	return GetAppInstance()->GetDomain();
}

shared_ptr<Task> AppInstanceInitializationContext::GetTask()
{
	return GetDomain()->GetSystem();
}

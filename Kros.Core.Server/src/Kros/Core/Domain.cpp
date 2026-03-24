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

#include "Domain.hpp"

#include <Kros/Core/detail/symbols.hpp>

#include "Kros/Core/Resources/detail/GeneralContentProvider.hpp"

#include "Contexts/Context.hpp"

using namespace std;
using namespace cupl;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

Symbol Domain::symbol()
{
	return symbols::Domain::symbol();
}

OpaqueClass Domain::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<Domain>();

	return gSymbolicType;
}

shared_ptr<Domain> Domain::GetCurrent()
{
	if (const auto& context = Context::GetCurrent())
		return context->GetDomain();
	else
		return nullptr;
}

Domain::Domain(shared_ptr<Domain> parent) :
	Opaque(symbolic_type()),
	mParent(move(parent)),
	mContentProviderGeneral(unique_ptr<GeneralContentProvider>(new GeneralContentProvider(this)))
{
}

shared_ptr<Domain> Domain::GetParent()
{
	return mParent.lock();
}

shared_ptr<System> Domain::GetSystem()
{
	if (auto system = dynamic_pointer_cast<System>(shared_from_this()))
		return system;
	else
		return GetParent()->GetSystem();
}

unordered_set<shared_ptr<Application>> Domain::GetApplications() const
{
	return unordered_set<shared_ptr<Application>>(mApplications);
}

registration<shared_ptr<Application>> Domain::RegisterApplication(shared_ptr<Application> application)
{
	// TODO: Assert Permission

	std::vector<registration<void>> subregistrations;

	for (const auto& taskClass : application->GetTaskClasses())
		subregistrations.push_back(RegisterTaskClass(taskClass));

	return {mApplications.insert(move(application)), move(subregistrations)};
}

optional<InterfaceDefinition> Domain::TryGetInterfaceDefinition(const Interface& interface) const
{
	// TODO: Assert Permission

	{
		optional<InterfaceDefinition> result;
		
		mInterfaceDefinitions.visit
		(
			interface,
			[&result](const auto& entry) { result = entry.second; }
		);

		if (result)
			return result;
	}

	if (const auto parent = mParent.lock())
		return parent->TryGetInterfaceDefinition(interface);
	else
		return nullopt;
}

registration<Interface> Domain::RegisterInterfaceDefinition(InterfaceDefinition interfaceDefinition)
{
	// TODO: Assert Permission

	auto interface = interfaceDefinition.GetInterface();
	return mInterfaceDefinitions.emplace(move(interface), move(interfaceDefinition));

	// TODO: Send InterefaceDefined event to Runtimes.
}

optional<ManagedModuleEntry> Domain::TryGetModuleEntry(ManagedModuleReference ref) const
{
	{
		optional<ManagedModuleEntry> result;

		mModuleEntries.visit_while
		(
			[&](const auto& entry)
			{
				if (entry.second.Info.IsReferencedBy(ref))
				{
					result = entry.second;
					return false;
				}
				else
					return true;
			}
		);

		if (result)
			return result;
	}

	if (const auto parent = mParent.lock())
		return parent->TryGetModuleEntry(move(ref));
	else
		return nullopt;
}

registration<ManagedModuleId> Domain::RegisterModuleEntry(ManagedModuleEntry moduleEntry)
{
	// TODO: Assert Permission

	auto id = moduleEntry.GetId();
	return mModuleEntries.emplace(move(id), move(moduleEntry));
}

const ContentProvider& Domain::GetGeneralContentProvider() const
{
	return *mContentProviderGeneral.get();
}

registration<shared_ptr<ContentProvider>> Domain::RegisterContentProvider(shared_ptr<ContentProvider> contentProvider)
{
	// TODO: Assert Permission
	
	return mContentProviders.insert(move(contentProvider));
}

unordered_set<TaskClass> Domain::GetTaskClasses() const
{
	return unordered_set<TaskClass>(mTaskClasses);
}

registration<TaskClass> Domain::RegisterTaskClass(TaskClass taskClass)
{
	// TODO: Assert Permission

	return mTaskClasses.insert(move(taskClass));
}

registration<shared_ptr<RuntimeFactory>> Domain::RegisterRuntimeFactory(shared_ptr<RuntimeFactory> runtimeFactory)
{
	// TODO: Detect redundant input classes.
	return mRuntimeFactories.insert(move(runtimeFactory));
}

shared_ptr<Runtime> Domain::CreateRuntime(const RuntimeSetup& runtimeSetup)
{
	shared_ptr<Runtime> result;

	mRuntimeFactories.visit_while
	(
		[&](const auto& runtimeFactory)
		{
			if (runtimeFactory->GetSetupType().Contains(runtimeSetup))
			{
				result = runtimeFactory->CreateRuntime(runtimeSetup);
				return false;
			}
			else
				return true;
		}
	);

	if (result)
		return result;
	else
		throw logic_error("No runtime factory supports the runtime setup type.");
}

shared_ptr<AppInstance> Domain::CreateAppInstance(shared_ptr<Application> application)
{
	auto appInstance =
		shared_ptr<AppInstance>
		(
			new AppInstance(dynamic_pointer_cast<Domain>(shared_from_this()), move(application))
		);

	appInstance->Initialize();
	return appInstance;
}

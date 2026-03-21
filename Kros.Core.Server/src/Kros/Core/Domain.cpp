#include "Domain.hpp"

#include <Kros/Core/detail/symbols.hpp>

#include "Kros/Core/Resources/detail/GeneralContentProvider.hpp"

#include "Contexts/Context.hpp"

using namespace std;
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
	return unordered_set<shared_ptr<Application>>(mApplications.begin(), mApplications.end());
}

registration<shared_ptr<Application>> Domain::RegisterApplication(shared_ptr<Application> application)
{
	// TODO: Assert Permission

	registration reg;

	for (const auto& taskClass : application->GetTaskClasses())
		reg = {reg, RegisterTaskClass(taskClass)};

	return {mApplications.insert(move(application)), reg};
}

const InterfaceDefinition* Domain::TryGetInterfaceDefinition(const Interface& interface) const
{
	// TODO: Assert Permission

	const auto iter = mInterfaceDefinitions.find(interface);
	if (iter != mInterfaceDefinitions.end())
		return &(iter->second);

	if (const auto parent = mParent.lock())
		return parent->TryGetInterfaceDefinition(interface);
	else
		return nullptr;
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
	for (const auto& moduleEntryById : mModuleEntries)
	{
		if (moduleEntryById.second.Info.IsReferencedBy(ref))
			return moduleEntryById.second;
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
	return unordered_set<TaskClass>(mTaskClasses.begin(), mTaskClasses.end());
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
	for (const auto& runtimeFactory : mRuntimeFactories)
	{
		if (runtimeFactory->GetSetupType().Contains(runtimeSetup))
			return runtimeFactory->CreateRuntime(runtimeSetup);
	}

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

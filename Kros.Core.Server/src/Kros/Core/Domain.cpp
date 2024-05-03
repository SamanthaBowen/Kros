#include "Domain.hpp"

#include <Kros/Core/detail/symbols.hpp>

#include "Kros/Core/Resources/detail/GeneralContentProvider.hpp"

#include "Context.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

Symbol Domain::symbol()
{
	return detail::symbols::Domain::symbol();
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

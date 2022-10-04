#include "Domain.hpp"

#include <Kros/Core/detail/symbols.hpp>
#include <Kros/Core/Symbolic/RootObject.hpp>
#include <Kros/Core/Symbolic/Expressions/Access.hpp>
#include <Kros/Core/Symbolic/Expressions/Literal.hpp>

#include "Kros/Core/Symbolic/detail/OpaqueFactoryManager.hpp"

#include "Context.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

namespace
{
	auto gOpaqueClassRegistration = OpaqueFactoryManager::RegisterOpaqueClass<Domain>();
}

Symbol Domain::symbol()
{
	return detail::symbols::Domain::symbol();
}

OpaqueClass Domain::symbolic_type()
{
	static const OpaqueClass gSymbolicType =
		(OpaqueClass)ThisContext::Evaluate(Access { (Expression)Literal { RootObject() }, symbol() });

	return gSymbolicType;
}

shared_ptr<Domain> Domain::GetCurrent()
{
	// TODO: The domain will always be the same, so we should cache it.

	return Context::GetCurrent()->GetDomain();
}

Domain::Domain(std::shared_ptr<detail::OpaqueStub> stub) :
	Opaque(move(stub))
{
}

shared_ptr<const InterfaceDefinition> Domain::TryGetInterfaceDefinition(const Interface& interface) const
{
	if (this == Domain::GetCurrent().get())
		return ThisDomain::TryGetInterfaceDefinition(interface);
	else
		throw logic_error("Using other Domains not yet supported.");
}

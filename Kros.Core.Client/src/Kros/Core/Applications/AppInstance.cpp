#include "AppInstance.hpp"

#include <Kros/Core/detail/symbols.hpp>
#include <Kros/Core/Symbolic/RootObject.hpp>
#include <Kros/Core/Symbolic/Expressions/Access.hpp>
#include <Kros/Core/Symbolic/Expressions/Literal.hpp>

#include "Kros/Core/Context.hpp"
#include "Kros/Core/Symbolic/detail/OpaqueFactoryManager.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

namespace
{
	auto gOpaqueClassRegistration = OpaqueFactoryManager::RegisterOpaqueClass<AppInstance>();
}

Symbol AppInstance::symbol()
{
	return detail::symbols::AppInstance::symbol();
}

OpaqueClass AppInstance::symbolic_type()
{
	static const OpaqueClass gSymbolicType =
		(OpaqueClass)ThisContext::Evaluate(Access { (Expression)Literal { RootObject() }, symbol() });

	return gSymbolicType;
}

shared_ptr<AppInstance> AppInstance::GetCurrent()
{
	// TODO: The App Instance will always be the same, so we should cache it.

	return Context::GetCurrent()->GetAppInstance();
}

AppInstance::AppInstance(std::shared_ptr<detail::OpaqueStub> stub) :
	Opaque(move(stub)),
	mDomain((shared_ptr<Domain>)ThisContext::Evaluate(Access { (Expression)Literal { (Object)this }, symbols::AppInstance::Domain::symbol() }))
{
}


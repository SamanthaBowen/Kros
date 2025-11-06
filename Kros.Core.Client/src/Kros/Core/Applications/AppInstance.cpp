#include "AppInstance.hpp"

#include <Kros/Core/detail/symbols.hpp>
#include <Kros/Core/Symbolic/RootObject.hpp>
#include <Kros/Core/Symbolic/Expressions/Access.hpp>
#include <Kros/Core/Symbolic/Expressions/Literal.hpp>

#include "Kros/Core/Contexts/Context.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueClassManager.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

namespace
{
	auto gOpaqueClassRegistration = OpaqueClassManager::Register<AppInstance>();
}

Symbol AppInstance::symbol()
{
	return detail::symbols::AppInstance::symbol();
}

OpaqueClass AppInstance::symbolic_type()
{
	static const OpaqueClass gSymbolicType =
		object_cast<OpaqueClass>(ThisContext::Evaluate(Access { Literal { RootObject() }, symbol() }));

	return gSymbolicType;
}

shared_ptr<AppInstance> AppInstance::GetCurrent()
{
	// TODO: The App Instance will always be the same, so we should cache it.

	return Context::GetCurrent()->GetAppInstance();
}

AppInstance::AppInstance(OpaqueAccess access) :
	Opaque(move(access)),
	mDomain(object_cast<shared_ptr<Domain>>(ThisContext::Evaluate(Access { Literal { (Object)this }, symbols::AppInstance::Domain::symbol() })))
{
}

#include "Task.hpp"

#include <Kros/Core/detail/symbols.hpp>
#include <Kros/Core/Symbolic/RootObject.hpp>
#include <Kros/Core/Symbolic/Expressions/Access.hpp>
#include <Kros/Core/Symbolic/Expressions/Literal.hpp>

#include "Kros/Core/Symbolic/Opaques/detail/OpaqueClassManager.hpp"

#include "Kros/Core/Contexts/Context.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

namespace
{
	auto gOpaqueClassRegistration = OpaqueClassManager::Register<Task>();
}

Symbol Task::symbol()
{
	return detail::symbols::Task::symbol();
}

OpaqueClass Task::symbolic_type()
{
	static const OpaqueClass gSymbolicType =
		object_cast<OpaqueClass>(ThisContext::Evaluate(Access { (Expression)Literal { RootObject() }, symbol() }));

	return gSymbolicType;
}

Task::Task(OpaqueAccess access) :
	Opaque(move(access))
{
}

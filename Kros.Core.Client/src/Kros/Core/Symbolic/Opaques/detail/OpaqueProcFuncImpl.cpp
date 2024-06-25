#include "OpaqueProcFuncImpl.hpp"

#include <Kros/Core/detail/ThisRuntime.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueProc.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp>
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueClassManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	auto gOpaqueClassRegistration = OpaqueClassManager::Register<OpaqueProcFuncImpl>();
}

OpaqueClass OpaqueProcFuncImpl::symbolic_type()
{
	return OpaqueProcFunc::symbolic_type();
}

OpaqueProcFuncImpl::OpaqueProcFuncImpl(OpaqueAccess access) :
	Opaque(move(access))
{
}

Object OpaqueProcFuncImpl::ApplyAndInvoke(const Object& argument)
{
	return ThisRuntime::detail::Invoke(((OpaqueAccess)this).GetId(), argument);
}

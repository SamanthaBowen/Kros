#include "OpaqueProcFuncImpl.hpp"

#include <Kros/Core/detail/Channel.hpp>
#include <Kros/Core/Symbolic/OpaqueProc.hpp>
#include <Kros/Core/Symbolic/OpaqueProcFunc.hpp>
#include <Kros/Core/Symbolic/detail/OpaqueManager.hpp>

#include "Kros/Core/Symbolic/detail/OpaqueFactoryManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	auto gOpaqueClassRegistration = OpaqueFactoryManager::RegisterOpaqueClass<OpaqueProcFuncImpl>();
}

OpaqueClass OpaqueProcFuncImpl::symbolic_type()
{
	return OpaqueProcFunc::symbolic_type();
}

OpaqueProcFuncImpl::OpaqueProcFuncImpl(std::shared_ptr<OpaqueStub> stub) :
	Opaque(move(stub))
{
}

Object OpaqueProcFuncImpl::ApplyAndInvoke(const Object& argument)
{
	return Channel::GetCurrent()->Invoke(OpaqueManager::GetId(this), argument);
}

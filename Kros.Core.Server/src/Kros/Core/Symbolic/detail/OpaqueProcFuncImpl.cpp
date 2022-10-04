#include "OpaqueProcFuncImpl.hpp"

#include <Kros/Core/Symbolic/OpaqueProcFunc.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueProcFuncImpl::OpaqueProcFuncImpl(function<Object(const Object&)> implementation) :
	Opaque(OpaqueProcFunc::symbolic_type()),
	mImplementation(move(implementation))
{
}

Object OpaqueProcFuncImpl::ApplyAndInvoke(const Object& argument) const
{
	return mImplementation(argument);
}

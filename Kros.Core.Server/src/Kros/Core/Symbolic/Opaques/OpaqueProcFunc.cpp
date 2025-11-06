#include <Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp>

#include "detail/OpaqueProcFuncImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueClass OpaqueProcFunc::symbolic_type()
{
	return OpaqueProcFuncImpl::symbolic_type();
}

OpaqueProcFunc::OpaqueProcFunc(shared_ptr<detail::OpaqueProcFuncImpl> impl) :
	mImpl(move(impl))
{
}

OpaqueProcFunc::OpaqueProcFunc(function<Object(const Object&)> implementation) :
	mImpl(make_shared<OpaqueProcFuncImpl>(move(implementation)))
{
}

OpaqueProcFunc::OpaqueProcFunc(SelfReferentialTag_t tag, function<Object(OpaqueProc)> selfReferentialImplementation) :
	mImpl(make_shared<OpaqueProcFuncImpl>(OpaqueProcFuncImpl::SelfReferentialTag, move(selfReferentialImplementation)))
{
}

OpaqueProcFunc::~OpaqueProcFunc()
{
}

OpaqueProcFunc::operator shared_ptr<Opaque>() const
{
	return mImpl;
}

Object OpaqueProcFunc::ApplyAndInvoke(const Object& argument) const
{
	return mImpl->ApplyAndInvoke(argument);
}

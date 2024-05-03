#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFunc.hpp>

#include <Kros/Core/Symbolic/detail/Serializers/Opaques.hpp>

#include "detail/OpaqueConstructorFuncImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueClass OpaqueConstructorFunc::symbolic_type()
{
	return OpaqueConstructorFuncImpl::symbolic_type();
}

OpaqueConstructorFunc::OpaqueConstructorFunc(Object other) :
	mImpl((shared_ptr<detail::OpaqueConstructorFuncImpl>)other)
{
}

OpaqueConstructorFunc::OpaqueConstructorFunc(shared_ptr<detail::OpaqueConstructorFuncImpl> impl) :
	mImpl(move(impl))
{
}

OpaqueConstructorFunc::~OpaqueConstructorFunc()
{
}

OpaqueConstructorFunc::operator shared_ptr<Opaque>() const
{
	return mImpl;
}

OpaqueConstructorFunc::operator Object() const
{
	return mImpl;
}

ConstructorInfo OpaqueConstructorFunc::GetInfo() const
{
	return mImpl->GetInfo();
}

OpaqueClass OpaqueConstructorFunc::GetConstructedClass() const
{
	return mImpl->GetConstructedClass();
}

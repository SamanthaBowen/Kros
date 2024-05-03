#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFunc.hpp>

#include <Kros/Core/Symbolic/Standard/Standard.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Opaques.hpp>

#include "detail/OpaqueConstructorFuncImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueClass OpaqueConstructorFunc::symbolic_type()
{
	static OpaqueClass sInstance = Standard::OpaqueConstructorFunc::value();

	return sInstance;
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

OpaqueClass OpaqueConstructorFunc::GetConstructedClass() const
{
	return mImpl->GetConstructedClass();
}

ConstructorInfo OpaqueConstructorFunc::GetInfo() const
{
	return mImpl->GetInfo();
}

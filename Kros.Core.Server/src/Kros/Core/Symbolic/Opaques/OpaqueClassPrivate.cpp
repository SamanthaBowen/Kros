#include <Kros/Core/Symbolic/Opaques/OpaqueClassPrivate.hpp>

#include <Kros/Utils/Casts.hpp>

#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFuncData.hpp>
#include "detail/OpaqueClassPrivateImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueClass OpaqueClassPrivate<void>::symbolic_type()
{
	return OpaqueClassPrivateImpl::symbolic_type();
}

OpaqueClassPrivate<void>::OpaqueClassPrivate(shared_ptr<OpaqueClassPrivateImpl> impl) :
	mImpl(move(impl))
{
}

OpaqueClassPrivate<void>::OpaqueClassPrivate(shared_ptr<Opaque> other) :
	mImpl(checked_dynamic_pointer_cast<OpaqueClassPrivateImpl>(move(other)))
{
}

OpaqueClassPrivate<void>::~OpaqueClassPrivate()
{
}

OpaqueClassPrivate<void>::operator shared_ptr<OpaqueClassPrivateImpl>() const
{
	return mImpl;
}

OpaqueClassPrivate<void>::operator shared_ptr<Opaque>() const
{
	return mImpl;
}

OpaqueClassPrivate<void>::operator Object() const
{
	return shared_ptr<Opaque>(*this);
}

OpaqueConstructorFunc OpaqueClassPrivate<void>::CreateOpaqueConstructorFunc(OpaqueConstructorFuncData data)
{
	return mImpl->CreateOpaqueConstructorFunc(move(data));
}

OpaqueConstructorFunc OpaqueClassPrivate<void>::CreateOpaqueConstructorFunc(ConstructorInfo info, Function implementation)
{
	return CreateOpaqueConstructorFunc(OpaqueConstructorFuncData { move(info), move(implementation) });
}

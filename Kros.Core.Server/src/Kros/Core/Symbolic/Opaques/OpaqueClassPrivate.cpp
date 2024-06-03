#include <Kros/Core/Symbolic/Opaques/OpaqueClassPrivate.hpp>

#include <Kros/Utils/Casts.hpp>

#include <Kros/Core/Symbolic/Opaques/OpaqueConstructorFuncData.hpp>
#include "detail/OpaqueClassPrivateImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool SymbolicTraits<OpaqueClassPrivate<void>>::Is(ObjectDataView data)
{
	return SymbolicTraits<shared_ptr<OpaqueClassPrivateImpl>>::Is(data);
}

OpaqueClassPrivate<void> SymbolicTraits<OpaqueClassPrivate<void>>::FromData(ObjectDataView data)
{
	return SymbolicTraits<shared_ptr<OpaqueClassPrivateImpl>>::FromData(data);
}

ObjectData SymbolicTraits<OpaqueClassPrivate<void>>::ToData(const OpaqueClassPrivate<void>& obj)
{
	return SymbolicTraits<shared_ptr<OpaqueClassPrivateImpl>>::ToData(obj.mImpl);
}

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

OpaqueClassPrivate<void>::OpaqueClassPrivate(Object other) :
	OpaqueClassPrivate(object_cast<shared_ptr<Opaque>>(other))
{
}

OpaqueClassPrivate<void>::~OpaqueClassPrivate()
{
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

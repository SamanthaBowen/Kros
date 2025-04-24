#include <Kros/Core/Symbolic/Opaques/OpaqueClassPrivate.hpp>

#include <Kros/Core/Symbolic/Standard/AccessLevels.hpp>
#include "detail/OpaqueClassPrivateImpl.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueClass OpaqueClassPrivate<void>::symbolic_type()
{
	static OpaqueClass sInstance = object_cast<OpaqueClass>(Standard::PrivateAccess::value().Apply(OpaqueClass::symbolic_type()));

	return sInstance;
}

OpaqueClassPrivate<void>::OpaqueClassPrivate(shared_ptr<OpaqueClassPrivateImpl> impl) :
	mImpl(move(impl))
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

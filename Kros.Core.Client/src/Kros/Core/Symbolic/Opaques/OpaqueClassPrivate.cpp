#include <Kros/Core/Symbolic/Opaques/OpaqueClassPrivate.hpp>

#include <Kros/Core/Symbolic/Standard/AccessLevels.hpp>
#include "detail/OpaqueClassPrivateImpl.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueClass OpaqueClassPrivate::symbolic_type()
{
	static OpaqueClass sInstance = (OpaqueClass)Standard::PrivateAccess::value().Apply(OpaqueClass::symbolic_type());

	return sInstance;
}

OpaqueClassPrivate::OpaqueClassPrivate(shared_ptr<OpaqueClassPrivateImpl> impl) :
	mImpl(move(impl))
{
}

OpaqueClassPrivate::~OpaqueClassPrivate()
{
}

OpaqueClassPrivate::operator shared_ptr<Opaque>() const
{
	return mImpl;
}

OpaqueClassPrivate::operator Object() const
{
	return shared_ptr<Opaque>(*this);
}

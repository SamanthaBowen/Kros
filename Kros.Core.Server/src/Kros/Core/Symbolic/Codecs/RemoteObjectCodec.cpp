#include "Kros/Core/Symbolic/Codecs/RemoteObjectCodec.hpp"

#include "Kros/Core/Context.hpp"
#include "Kros/Core/detail/RemoteObjectManager.hpp"

using namespace std;

using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;
using namespace Kros::Core::Symbolic::Codecs;

static inline shared_ptr<Domain> GetCurrentDomain()
{
	return Context::GetCurrent()->GetDomain();
}

template <boost::endian::order EncodedOrder>
shared_ptr<RemoteObject> RemoteObjectCodec<EncodedOrder>::ReadObject(RemoteReference ref) const
{
	return GetCurrentDomain()->mRemoteObjects.Share(ref);
}

template <boost::endian::order EncodedOrder>
RemoteReference RemoteObjectCodec<EncodedOrder>::WriteObject(const shared_ptr<RemoteObject> &object) const
{
	return GetCurrentDomain()->mRemoteObjects.Give(object);
}

template class Codecs::RemoteObjectCodec<boost::endian::order::big>;
template class Codecs::RemoteObjectCodec<boost::endian::order::little>;

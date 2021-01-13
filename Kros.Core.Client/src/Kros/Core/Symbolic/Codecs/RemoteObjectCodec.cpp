#include "Kros/Core/Symbolic/Codecs/RemoteObjectCodec.hpp"

#include "Kros/Core/RemoteObject.hpp"
#include "Kros/Core/detail/RemoteObjectManager.hpp"

using namespace std;

using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::Codecs;

template <boost::endian::order EncodedOrder>
shared_ptr<RemoteObject> RemoteObjectCodec<EncodedOrder>::ReadObject(RemoteReference ref) const
{
	return RemoteObjectManager::GetInstance().Use(ref);
}

template <boost::endian::order EncodedOrder>
RemoteReference RemoteObjectCodec<EncodedOrder>::WriteObject(const shared_ptr<RemoteObject> &object) const
{
	return RemoteObjectManager::GetInstance().Host(object);
}

template class Codecs::RemoteObjectCodec<boost::endian::order::big>;
template class Codecs::RemoteObjectCodec<boost::endian::order::little>;

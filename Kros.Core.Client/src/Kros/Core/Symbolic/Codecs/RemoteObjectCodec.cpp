#include "Unicorn/Core/Symbolic/Codecs/RemoteObjectCodec.hpp"

#include "Unicorn/Core/RemoteObject.hpp"
#include "Unicorn/Core/detail/RemoteObjectManager.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::Codecs;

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

#include "Kros/Core/Symbolic/Codecs/UniqueCodec.hpp"

#include "Kros/Core/detail/RemoteObjectManager.hpp"

#include "Kros/Core/Symbolic/detail/NamespaceImpl.hpp"
#include "Kros/Core/Symbolic/detail/FunctionImpl.hpp"
#include "Kros/Core/Symbolic/detail/ProcedureImpl.hpp"

using namespace std;

using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;
using namespace Kros::Core::Symbolic::Codecs;

template <boost::endian::order EncodedOrder>
Namespace UniqueCodec<EncodedOrder>::ReadNamespace(RemoteReference ref) const
{
	return Namespace(RemoteObjectManager::GetInstance().UseNamespace(ref));
}

template <boost::endian::order EncodedOrder>
Function UniqueCodec<EncodedOrder>::ReadFunction(RemoteReference ref) const
{
	return Function(RemoteObjectManager::GetInstance().UseFunction(ref));
}

template <boost::endian::order EncodedOrder>
Procedure UniqueCodec<EncodedOrder>::ReadProcedure(RemoteReference ref) const
{
	return Procedure(RemoteObjectManager::GetInstance().UseProcedure(ref));
}

template <boost::endian::order EncodedOrder>
RemoteReference UniqueCodec<EncodedOrder>::WriteNamespace(const Namespace &namespace_) const
{
	return RemoteObjectManager::GetInstance().Host(namespace_.mImpl);
}

template <boost::endian::order EncodedOrder>
RemoteReference UniqueCodec<EncodedOrder>::WriteFunction(const Function &function) const
{
	return RemoteObjectManager::GetInstance().Host(function.mImpl);
}

template <boost::endian::order EncodedOrder>
RemoteReference UniqueCodec<EncodedOrder>::WriteProcedure(const Procedure &procedure) const
{
	return RemoteObjectManager::GetInstance().Host(procedure.mImpl);
}

template class Codecs::UniqueCodec<boost::endian::order::big>;
template class Codecs::UniqueCodec<boost::endian::order::little>;

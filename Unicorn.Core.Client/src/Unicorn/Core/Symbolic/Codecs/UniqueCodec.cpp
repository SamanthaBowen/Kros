#include "Unicorn/Core/Symbolic/Codecs/UniqueCodec.hpp"

#include "Unicorn/Core/detail/RemoteObjectManager.hpp"

#include "Unicorn/Core/Symbolic/detail/NamespaceImpl.hpp"
#include "Unicorn/Core/Symbolic/detail/FunctionImpl.hpp"
#include "Unicorn/Core/Symbolic/detail/ProcedureImpl.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Codecs;

template <boost::endian::order EncodedOrder>
Namespace UniqueCodec<EncodedOrder>::ReadNamespace(RemoteReference ref) const
{
	return Namespace(RemoteObjectManager::GetInstance().UseSpecific<NamespaceImpl>(ref));
}

template <boost::endian::order EncodedOrder>
Function UniqueCodec<EncodedOrder>::ReadFunction(RemoteReference ref) const
{
	return Function(RemoteObjectManager::GetInstance().UseSpecific<FunctionImpl>(ref));
}

template <boost::endian::order EncodedOrder>
Procedure UniqueCodec<EncodedOrder>::ReadProcedure(RemoteReference ref) const
{
	return Procedure(RemoteObjectManager::GetInstance().UseSpecific<ProcedureImpl>(ref));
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

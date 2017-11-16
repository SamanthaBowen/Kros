#include "Unicorn/Core/Symbolic/Codecs/UniqueCodec.hpp"

#include "Unicorn/Core/Context.hpp"

#include "Unicorn/Core/Symbolic/detail/NamespaceImpl.hpp"
#include "Unicorn/Core/Symbolic/detail/FunctionImpl.hpp"
#include "Unicorn/Core/Symbolic/detail/ProcedureImpl.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Codecs;

static inline shared_ptr<Domain> GetCurrentDomain()
{
	return Context::GetCurrent()->GetDomain();
}

template <boost::endian::order EncodedOrder>
Namespace UniqueCodec<EncodedOrder>::ReadNamespace(RemoteReference ref) const
{
	return Namespace(GetCurrentDomain()->mRemoteObjects.ShareSpecific<NamespaceImpl>(ref));
}

template <boost::endian::order EncodedOrder>
Function UniqueCodec<EncodedOrder>::ReadFunction(RemoteReference ref) const
{
	return Function(GetCurrentDomain()->mRemoteObjects.ShareSpecific<FunctionImpl>(ref));
}

template <boost::endian::order EncodedOrder>
Procedure UniqueCodec<EncodedOrder>::ReadProcedure(RemoteReference ref) const
{
	return Procedure(GetCurrentDomain()->mRemoteObjects.ShareSpecific<ProcedureImpl>(ref));
}

template <boost::endian::order EncodedOrder>
RemoteReference UniqueCodec<EncodedOrder>::WriteNamespace(const Namespace &namespace_) const
{
	return GetCurrentDomain()->mRemoteObjects.Give(namespace_.mImpl);
}

template <boost::endian::order EncodedOrder>
RemoteReference UniqueCodec<EncodedOrder>::WriteFunction(const Function &function) const
{
	return GetCurrentDomain()->mRemoteObjects.Give(function.mImpl);
}

template <boost::endian::order EncodedOrder>
RemoteReference UniqueCodec<EncodedOrder>::WriteProcedure(const Procedure &procedure) const
{
	return GetCurrentDomain()->mRemoteObjects.Give(procedure.mImpl);
}

template class Codecs::UniqueCodec<boost::endian::order::big>;
template class Codecs::UniqueCodec<boost::endian::order::little>;

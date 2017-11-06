#include "Context.hpp"

#include <shared_mutex>

#include <boost/bimap/bimap.hpp>
#include <boost/bimap/unordered_set_of.hpp>
#include <boost/iostreams/device/file_descriptor.hpp>
#include <boost/iostreams/stream.hpp>

#include "Runtime.hpp"
#include "detail/LocalRuntime.hpp"
#include "detail/RuntimeProtocol.hpp"
#include "Symbolic/detail/UniqueImpl.hpp"
#include "Symbolic/detail/NamespaceImpl.hpp"
#include "Symbolic/detail/FunctionImpl.hpp"
#include "Symbolic/detail/ProcedureImpl.hpp"

using namespace std;
using namespace boost::bimaps;
using namespace Unicorn::Utils;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;
using namespace Unicorn::Core::Symbolic::Expressions;

namespace
{
	bimap
	<
		unordered_set_of<shared_ptr<Interface>>,
		unordered_set_of<uint32_t>
	> &GetInterfaces()
	{
		static bimap
		<
			unordered_set_of<shared_ptr<Interface>>,
			unordered_set_of<uint32_t>
		> sInterfaces;

		return sInterfaces;
	}

	shared_mutex &GetInterfacesMutex()
	{
		static shared_mutex sInterfacesMutex;

		return sInterfacesMutex;
	}

	auto &GetUniques()
	{
		static unordered_map<uint64_t, shared_ptr<UniqueImpl>> sUniques
		{
			{Namespace::RootNamespaceIndex, NamespaceImpl::GetRootNamespace()}
		};

		return sUniques;
	}

	// TODO: GetUniquesMutex;
}

const shared_ptr<Context> &Context::GetCurrent()
{
	static thread_local std::shared_ptr<Context> stCurrent = Runtime::GetCurrent();

	return stCurrent;
}

Symbol CurrentContext::GetSymbol(uint64_t index)
{
	shared_lock lk { GetInterfacesMutex() };

	uint32_t interfaceIndex = (index >> 32);

	const auto &interface = GetInterfaces().right.at(interfaceIndex);
	return interface->GetSymbol(index & 0xffffffff);
}

uint64_t CurrentContext::GetSymbolIndex(Symbolic::Symbol symbol)
{
	shared_lock lk { GetInterfacesMutex() };

	return
		(uint64_t(GetInterfaces().left.at(symbol.GetInterface())) << 32) |
		symbol.mHalfIndex;
}

shared_ptr<Interface> CurrentContext::ImportInterface(const Id &id)
{
	unique_lock lk { GetInterfacesMutex() };

	// TODO: Check if already imported?

	auto halfIndex = RuntimeProtocol::ImportInterface(id);
	auto interface = shared_ptr<Interface>(new Interface(id, false));
	GetInterfaces().left.insert({interface, halfIndex});
	return interface;
}

shared_ptr<Interface> CurrentContext::ExportInterface(const Id &id)
{
	unique_lock lk { GetInterfacesMutex() };

	// TODO: Check if already imported?

	auto halfIndex = RuntimeProtocol::ExportInterface(id);
	auto interface = shared_ptr<Interface>(new Interface(id, true));
	GetInterfaces().left.insert({interface, halfIndex});

	return interface;
}

Namespace CurrentContext::GetNamespace(uint64_t index)
{
	// TODO: Lock

	return Namespace(static_pointer_cast<NamespaceImpl>(GetUniques().at(index)));
}

Function CurrentContext::GetFunction(uint64_t index)
{
	// TODO: Lock

	return Function(static_pointer_cast<FunctionImpl>(GetUniques().at(index)));
}

Procedure CurrentContext::GetProcedure(uint64_t index)
{
	// TODO: Lock

	return Procedure(static_pointer_cast<ProcedureImpl>(GetUniques().at(index)));
}

uint64_t CurrentContext::GetNamespaceIndex(const Namespace &namespace_)
{
	return namespace_.mImpl->mIndex;
}

uint64_t CurrentContext::GetFunctionIndex(const Function &function)
{
	return function.mImpl->mIndex;
}

uint64_t CurrentContext::GetProcedureIndex(const Procedure &procedure)
{
	return procedure.mImpl->mIndex;
}

SymbolicObject CurrentContext::EvaluateImpl(const Expression &expression)
{
	return LocalRuntime::GetInstance()->RemoteEvaluateImpl(expression);
}

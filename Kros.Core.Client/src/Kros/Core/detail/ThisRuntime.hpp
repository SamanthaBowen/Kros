#ifndef Kros_Core_detail_ThisRuntime_hpp
#define Kros_Core_detail_ThisRuntime_hpp

#include <memory>
#include <Kros/Core/Contexts/DelegatedEvaluation.hpp>
#include <Kros/Core/Symbolic/Symbol.hpp>
#include <Kros/Core/Symbolic/InterfaceDefinition.hpp>
#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"
#include <Kros/Core/Symbolic/Opaques/OpaqueClass.hpp>

namespace Kros::Core
{
	namespace detail
	{
		class Channel;
		class OpaqueManagerImpl;
	}

	namespace ThisRuntime::detail
	{
		[[nodiscard]] std::shared_ptr<Core::detail::Channel> GetCurrentChannel();

		Core::detail::OpaqueManagerImpl& GetOpaqueManagerImpl();
		[[nodiscard]] OpaqueId GetOpaqueClassOpaqueId();
		[[nodiscard]] OpaqueClass GetOpaqueClass(OpaqueId id);
		Object Invoke(OpaqueId opaqueProcFuncId, Object argument);
		void ReleaseOpaqueStub(OpaqueId id);
		void ReleaseOpaqueAccess(OpaqueId id);
		OpaqueAccess CreateRuntimeOpaqueProcFunc();
		void ReturnDelegatedEvaluation(Object result);
		void ThrowDelegatedEvaluation(/* TODO: Exception */);
		void NameAppInstanceOpaqueProcFunc(OpaqueId opaqueProcFuncId, Symbol symbol);

		[[nodiscard]] std::shared_ptr<Context> GetCurrentContext();
	}
}

#endif

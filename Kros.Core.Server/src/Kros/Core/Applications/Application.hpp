#ifndef Kros_Core_Applications_Application_hpp
#define Kros_Core_Applications_Application_hpp

#include <future>
#include <Kros/Utils/Poly/poly_any.hpp>
#include <Kros/Core/Symbolic/Opaques/Opaque.hpp>
#include <Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp>
#include "Kros/Core/Runtimes/RuntimeSetup.hpp"

namespace Kros::Core
{
	class AppInstance;

	class Application :
		public Opaque
	{
		public:
			using direct_bases = std::tuple<Opaque>;

			static Symbol symbol();
			static OpaqueClass symbolic_type();

			Application(Utils::poly_any<RuntimeSetup> initialRuntimeSetup);
			Application(std::unordered_set<Symbol> instanceNamedOpaqueProcFuncSymbols, Utils::poly_any<RuntimeSetup> initialRuntimeSetup);

			// TODO: Replace with exported App Instance info
			// Instance Opaque Proc Funcs
			const std::unordered_set<Symbol>& GetInstanceNamedOpaqueProcFuncSymbols() const;
			std::future<OpaqueProcFunc> GetInstanceNamedOpaqueProcFunc(Symbol symbol);

			const Utils::poly_any<RuntimeSetup>& GetInitialRuntimeSetup() const;
			// TODO: GetSpecifiedPermissions
		private:
			std::unordered_set<Symbol> mInstanceNamedOpaqueProcFuncSymbols;
			Utils::poly_any<RuntimeSetup> mInitialRuntimeSetup;

			std::shared_ptr<AppInstance> CreateAppInstance();
	};

	inline const std::unordered_set<Symbol>& Application::GetInstanceNamedOpaqueProcFuncSymbols() const
	{
		return mInstanceNamedOpaqueProcFuncSymbols;
	}

	inline const Utils::poly_any<RuntimeSetup>& Application::GetInitialRuntimeSetup() const
	{
		return mInitialRuntimeSetup;
	}
}

#endif
